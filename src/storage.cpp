#include "storage.hpp"

#include <charconv>
#include <format>
#include <fstream>
#include <optional>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

namespace {

// Wrap in quotes if needed, and double any quote inside
std::string escape_field(const std::string& field) {
    if (field.find_first_of(",\"\n") == std::string::npos) return field;
    std::string out = "\"";
    for (char c : field) {
        if (c == '"') out += '"';
        out += c;
    }
    out += '"';
    return out;
}

// Split one CSV line into fields, understanding quotes. nullopt if a quote is left open.
std::optional<std::vector<std::string>> split_csv(std::string_view line) {
    std::vector<std::string> fields;
    std::string current;
    bool in_quotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (in_quotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';  // two quotes in a row mean one literal quote
                    ++i;
                } else {
                    in_quotes = false;
                }
            } else {
                current += c;
            }
        } else if (c == '"') {
            in_quotes = true;
        } else if (c == ',') {
            fields.push_back(std::move(current));
            current.clear();
        } else {
            current += c;
        }
    }
    if (in_quotes) return std::nullopt;
    fields.push_back(std::move(current));
    return fields;
}

std::optional<Expense> parse_expense_line(std::string_view line) {
    const auto fields = split_csv(line);
    if (!fields || fields->size() != 4) return std::nullopt;

    Expense e{};
    const std::string& id_text = (*fields)[0];
    const auto id_result = std::from_chars(id_text.data(), id_text.data() + id_text.size(), e.id);
    if (id_result.ec != std::errc{} || id_result.ptr != id_text.data() + id_text.size())
        return std::nullopt;

    const auto paise = parse_amount((*fields)[1]);
    if (!paise) return std::nullopt;
    e.paise = *paise;

    if ((*fields)[2].empty()) return std::nullopt;
    e.category = (*fields)[2];
    e.description = (*fields)[3];
    return e;
}

}  // namespace

std::vector<Expense> load(const std::filesystem::path& path) {
    std::vector<Expense> expenses;
    if (!std::filesystem::exists(path)) return expenses;  // first run is normal

    std::ifstream in(path);
    if (!in) throw std::runtime_error(std::format("cannot open {}", path.string()));

    std::string line;
    std::size_t line_number = 0;
    while (std::getline(in, line)) {
        ++line_number;
        if (line_number == 1) continue;  // header
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        auto expense = parse_expense_line(line);
        if (!expense) {
            throw std::runtime_error(std::format("{}:{}: invalid line", path.string(), line_number));
        }
        expenses.push_back(std::move(*expense));
    }
    return expenses;
}

void save(const std::filesystem::path& path, const std::vector<Expense>& expenses) {
    // Write to a temp file first so a crash can't leave a half-written data file
    std::filesystem::path temp = path;
    temp += ".tmp";
    {
        std::ofstream out(temp);
        if (!out) throw std::runtime_error(std::format("cannot write {}", temp.string()));
        std::println(out, "id,amount,category,description");
        for (const Expense& e : expenses) {
            std::println(out, "{},{},{},{}", e.id, format_amount(e.paise),
                         escape_field(e.category), escape_field(e.description));
        }
        out.flush();
        if (!out) throw std::runtime_error(std::format("failed writing {}", temp.string()));
    }  // the stream closes here (RAII)
    std::filesystem::rename(temp, path);
}