#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <print>
#include <string>
#include <string_view>
#include <vector>

#include "commands.hpp"
#include "expense.hpp"
#include "storage.hpp"

namespace {

constexpr std::string_view usage = R"(Usage:
  expenses add <amount> <category> "<description>"
  expenses list
  expenses help)";

std::filesystem::path data_file() {
    if (const char* path = std::getenv("EXPENSES_FILE")) return path;
    return "expenses.csv";
}

int run(const std::vector<std::string_view>& args) {
    if (args.empty()) {
        std::println(std::cerr, "{}", usage);
        return 2;
    }

    const std::string_view command = args[0];
    if (command == "help") {
        std::println("{}", usage);
        return 0;
    }

    const auto path = data_file();
    if (command == "list") {
        list_expenses(load(path));
        return 0;
    }
    if (command == "add") {
        if (args.size() != 4) {
            std::println(std::cerr, "{}", usage);
            return 2;
        }
        const auto amount = parse_amount(args[1]);
        if (!amount) {
            std::println(std::cerr, "error: {}", describe(amount.error()));
            return 2;
        }
        if (args[2].empty()) {
            std::println(std::cerr, "error: category must not be empty");
            return 2;
        }
        auto expenses = load(path);
        add_expense(expenses, *amount, std::string(args[2]), std::string(args[3]));
        save(path, expenses);
        return 0;
    }

    std::println(std::cerr, "error: unknown command '{}'\n{}", command, usage);
    return 2;
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string_view> args(argv + 1, argv + argc);
    try {
        return run(args);
    } catch (const std::exception& e) {
        std::println(std::cerr, "error: {}", e.what());
        return 1;
    }
}