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

}  // namespace

int main(int argc, char* argv[]) {
    // argv strings live for the whole program, so these views stay valid
    const std::vector<std::string_view> args(argv + 1, argv + argc);
    if (args.empty()) {
        std::println(std::cerr, "{}", usage);
        return 2;
    }

    // Hard-coded until stage 3 adds saving
    std::vector<Expense> expenses = {
        {1, 25050, "food", "Lunch with team"},
        {2, 120000, "transport", "Metro pass"},
    };

    const std::string_view command = args[0];
    if (command == "help") {
        std::println("{}", usage);
        return 0;
    }
    if (command == "list") {
        list_expenses(expenses);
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
        add_expense(expenses, *amount, std::string(args[2]), std::string(args[3]));
        return 0;
    }

    std::println(std::cerr, "error: unknown command '{}'\n{}", command, usage);
    return 2;
}