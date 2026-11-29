#include <vector>

int main()
{
    const std::vector<int> source{10, 20, 30, 40, 50,
                                  60, 70, 80, 90, 100};
    std::vector<int> destination;
    destination.reserve(source.size());

    for (const auto number : source)
    {
        destination.push_back(number);
    }

    return 0;
}
