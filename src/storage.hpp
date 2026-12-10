#pragma once

#include <filesystem>
#include <vector>

#include "expense.hpp"

std::vector<Expense> load(const std::filesystem::path& path);
void save(const std::filesystem::path& path, const std::vector<Expense>& expenses);