// Example 4.1: Copying a vector element by element
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

void printValues(const std::string& label, const std::vector<int>& values)
{
    std::cout << label << " (size " << values.size() << "):";
    for (const int value : values)
    {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}

int main()
{
    const std::vector<int> source{12, 7, 33, 41, 5, 18, 26, 9, 50, 14};
    std::vector<int> destination;

    std::cout << "Before copying\n";
    printValues("source     ", source);
    printValues("destination", destination);

    // One allocation up front; push_back() then never needs to reallocate.
    destination.reserve(source.size());

    for (std::size_t index{}; index < source.size(); ++index)
    {
        destination.push_back(source[index]);
    }

    std::cout << "\nAfter copying\n";
    printValues("source     ", source);
    printValues("destination", destination);

    if (!destination.empty())
    {
        destination[0] = 999;
    }

    std::cout << "\nAfter setting destination[0] to 999\n";
    printValues("source     ", source);
    printValues("destination", destination);

    std::cout << "\nsource[0] is still " << source[0]
              << ": each vector owns its own elements.\n";
    return 0;
}
