#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "expense.hpp"

void add_expense(std::vector<Expense>& expenses, std::int64_t paise,
                 std::string category, std::string description);
void list_expenses(const std::vector<Expense>& expenses);