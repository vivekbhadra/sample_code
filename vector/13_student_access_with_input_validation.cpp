/*
 * Assignment 4, Question 3: Accessing student records
 *
 * Your student database contains 20 students stored in a
 * std::vector<Student>.
 *
 * The college administration wants to retrieve student records based on
 * their position in the database.
 *
 * Requirements:
 * 1. Ask the user to enter the index of a student record.
 * 2. Retrieve and display the corresponding student's details.
 * 3. Allow the user to retrieve multiple student records without restarting
 *    the program.
 * 4. If the requested index does not correspond to an existing student,
 *    display an appropriate error message and allow the user to try again.
 *
 * Test your implementation using the following index values:
 * 0, 5, 19, 20, 100, -1.
 */

// Example 4.3: Retrieving student records by index
#include <charconv>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

struct Student
{
    int id{};
    std::string name;
    double averageMark{};
};

void printStudent(const Student &student)
{
    std::cout << "  ID:           " << student.id << '\n'
              << "  Name:         " << student.name << '\n'
              << "  Average mark: " << std::fixed << std::setprecision(1) << student.averageMark << '\n';
}

std::string_view trim(std::string_view text)
{
    const auto first{ text.find_first_not_of(" \t\r") };
    if (first == std::string_view::npos)
    {
        return {};
    }
    const auto last{ text.find_last_not_of(" \t\r") };
    return text.substr(first, last - first + 1);
}

enum class ParseResult
{
    ok,
    empty,
    notANumber,
    tooLarge
};

// Accepts the line only if the whole of it is one integer, so "5abc" and
// "2.5" are rejected instead of being read as 5 or 2.
ParseResult parseIndex(std::string_view text, long long &index)
{
    if (text.empty())
    {
        return ParseResult::empty;
    }
    const char *const end{ text.data() + text.size() };
    const auto [ptr, error]{ std::from_chars(text.data(), end, index) };
    if (error == std::errc::result_out_of_range)
    {
        return ParseResult::tooLarge;
    }
    if (error != std::errc{} || ptr != end)
    {
        return ParseResult::notANumber;
    }
    return ParseResult::ok;
}

int main()
{
    const std::vector<Student> students{
        { 1001, "Asha Patel", 68.5 },     { 1002, "Ben Clarke", 72.0 },     { 1003, "Chloe Evans", 81.5 },
        { 1004, "Daniel Okafor", 59.0 },  { 1005, "Emma Fischer", 90.5 },   { 1006, "Farhan Ali", 64.0 },
        { 1007, "Grace Kim", 77.5 },      { 1008, "Harry Wilson", 55.5 },   { 1009, "Isla Murray", 88.0 },
        { 1010, "James Novak", 70.0 },    { 1011, "Kavya Rao", 93.0 },      { 1012, "Liam O'Brien", 61.5 },
        { 1013, "Maya Santos", 79.0 },    { 1014, "Noah Brown", 66.5 },     { 1015, "Olivia Chen", 84.0 },
        { 1016, "Priya Shah", 73.5 },     { 1017, "Quentin Dubois", 58.0 }, { 1018, "Ruby Taylor", 87.5 },
        { 1019, "Samuel Adeyemi", 69.0 }, { 1020, "Tara Singh", 95.0 }
    };

    std::cout << "The database holds " << students.size() << " students "
              << "(valid indices 0 to " << students.size() - 1 << ").\n";

    std::string line;
    while (true)
    {
        std::cout << "\nEnter a student index (or q to quit): ";
        if (!std::getline(std::cin, line))
        {
            std::cout << '\n';
            break; // end of input
        }

        const std::string_view input{ trim(line) };
        if (input == "q" || input == "Q")
        {
            break;
        }

        long long index{};
        const ParseResult result{ parseIndex(input, index) };
        if (result == ParseResult::empty)
        {
            std::cout << "Error: please enter an index.\n";
            continue;
        }
        if (result == ParseResult::notANumber)
        {
            std::cout << "Error: \"" << input << "\" is not a whole number.\n";
            continue;
        }
        if (result == ParseResult::tooLarge)
        {
            std::cout << "Error: " << input << " is far outside the valid range.\n";
            continue;
        }

        // The sign is tested first, so -1 is rejected before any conversion
        // to an unsigned type. (C++20's std::ssize() would allow a plain
        // signed comparison; this program targets C++17.)
        if (index < 0 || static_cast<std::size_t>(index) >= students.size())
        {
            std::cout << "Error: no student at index " << index << ". Enter a value from 0 to " << students.size() - 1
                      << ".\n";
            continue;
        }

        std::cout << "Student at index " << index << ":\n";
        printStudent(students[static_cast<std::size_t>(index)]);
    }

    std::cout << "Goodbye.\n";
    return 0;
}