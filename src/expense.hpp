#pragma once

#include <cstdint>
#include <expected>
#include <string>
#include <string_view>

struct Expense {
    int id;
    std::int64_t paise;
    std::string category;
    std::string description;
};

enum class AmountError { Empty, Invalid, NotPositive, TooManyDecimals, TooLarge };

std::string_view describe(AmountError error);
std::expected<std::int64_t, AmountError> parse_amount(std::string_view text);
std::string format_amount(std::int64_t paise);