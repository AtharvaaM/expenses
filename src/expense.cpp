#include "expense.hpp"

#include <algorithm>
#include <charconv>
#include <format>
#include <limits>
#include <system_error>

namespace {

bool all_digits(std::string_view s) {
    return std::ranges::all_of(s, [](char c) { return c >= '0' && c <= '9'; });
}

}  // namespace

std::string_view describe(AmountError error) {
    switch (error) {
        case AmountError::Empty:           return "amount is missing";
        case AmountError::Invalid:         return "invalid amount";
        case AmountError::NotPositive:     return "amount must be positive";
        case AmountError::TooManyDecimals: return "at most two decimal places";
        case AmountError::TooLarge:        return "amount too large";
    }
    return "invalid amount";
}

std::expected<std::int64_t, AmountError> parse_amount(std::string_view text) {
    if (text.empty()) return std::unexpected(AmountError::Empty);
    if (text.front() == '-') return std::unexpected(AmountError::NotPositive);

    // Split "250.50" into "250" and "50"
    const auto dot = text.find('.');
    const std::string_view whole_text = text.substr(0, dot);
    const std::string_view frac_text =
        (dot == std::string_view::npos) ? std::string_view{} : text.substr(dot + 1);

    if (whole_text.empty() || !all_digits(whole_text)) return std::unexpected(AmountError::Invalid);
    if (dot != std::string_view::npos && (frac_text.empty() || !all_digits(frac_text)))
        return std::unexpected(AmountError::Invalid);
    if (frac_text.size() > 2) return std::unexpected(AmountError::TooManyDecimals);

    std::int64_t whole = 0;
    const auto result = std::from_chars(whole_text.data(), whole_text.data() + whole_text.size(), whole);
    if (result.ec == std::errc::result_out_of_range) return std::unexpected(AmountError::TooLarge);
    if (whole > std::numeric_limits<std::int64_t>::max() / 100 - 1)
        return std::unexpected(AmountError::TooLarge);

    std::int64_t frac = 0;
    if (!frac_text.empty()) {
        std::from_chars(frac_text.data(), frac_text.data() + frac_text.size(), frac);
        if (frac_text.size() == 1) frac *= 10;  // "250.5" means 50 paise
    }

    const std::int64_t paise = whole * 100 + frac;
    if (paise == 0) return std::unexpected(AmountError::NotPositive);
    return paise;
}

std::string format_amount(std::int64_t paise) {
    return std::format("{}.{:02}", paise / 100, paise % 100);
}