#include "commands.hpp"

#include <algorithm>
#include <print>
#include <utility>

void add_expense(std::vector<Expense>& expenses, std::int64_t paise,
                 std::string category, std::string description) {
    int next_id = 1;
    for (const Expense& e : expenses) next_id = std::max(next_id, e.id + 1);
    expenses.push_back(Expense{next_id, paise, std::move(category), std::move(description)});
    std::println("Added expense #{}", next_id);
}

void list_expenses(const std::vector<Expense>& expenses) {
    if (expenses.empty()) {
        std::println("No expenses yet");
        return;
    }
    std::println("{:>3}  {:>9}  {:<10}  {}", "ID", "Amount", "Category", "Description");
    for (const Expense& e : expenses) {
        std::println("{:>3}  {:>9}  {:<10}  {}", e.id, format_amount(e.paise), e.category, e.description);
    }
}