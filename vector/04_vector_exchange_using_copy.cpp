#include <vector>

int main()
{
    std::vector<int> first{10, 20, 30, 40, 50};
    std::vector<int> second{100, 200, 300};

    const std::vector<int> temporary = first;
    first = second;
    second = temporary;

    return 0;
}
