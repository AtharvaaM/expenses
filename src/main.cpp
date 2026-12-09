#include <iostream>
#include <print>
#include <string_view>

namespace
{
    constexpr std::string_view usage = R"(Usage:
    expenses add <amount> <category> "<description>"
    expenses list
    expenses help)";
};

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::println(std::cerr, "{}", usage);
        return 2;
    }
    const std::string_view command = argv[1];
    if (command == "help")
    {
        std::println("{}",usage);
        return 0;
    }

    std::println(std::cerr, "error: unknown command '{}'\n{}",command,usage);
    return 2;

}