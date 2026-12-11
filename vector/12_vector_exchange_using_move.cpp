/*
 * Assignment 4, Question 2: Exchanging the contents of two vectors
 *
 * Write a C++ program that initializes two vectors with different values and
 * different numbers of elements.
 *
 * Exchange the contents of the two vectors without using any STL algorithm.
 *
 * Display the contents of both vectors before and after the operation.
 */

// Example 4.2: Exchanging the contents of two vectors
#include <iostream>
#include <string>
#include <utility>
#include <vector>

void printValues(const std::string &label, const std::vector<int> &values)
{
    std::cout << label << " (size " << values.size() << "):";
    for (const int value : values)
    {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}

// Moves transfer each vector's internal storage, so no element is copied.
// std::move is a cast declared in <utility>; it is not an algorithm.
void exchangeContents(std::vector<int> &first, std::vector<int> &second)
{
    if (&first == &second)
    {
        return; // exchanging a vector with itself changes nothing
    }

    std::vector<int> temporary{ std::move(first) };
    first = std::move(second);
    second = std::move(temporary);
}

int main()
{
    std::vector<int> first{ 1, 2, 3, 4, 5, 6 };
    std::vector<int> second{ 100, 200, 300 };

    std::cout << "Before the exchange\n";
    printValues("first ", first);
    printValues("second", second);

    exchangeContents(first, second);

    std::cout << "\nAfter the exchange\n";
    printValues("first ", first);
    printValues("second", second);
    return 0;
}