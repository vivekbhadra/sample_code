#include <algorithm>
#include <iterator>
#include <vector>

int main()
{
    const std::vector<int> source{10, 20, 30, 40, 50,
                                  60, 70, 80, 90, 100};
    std::vector<int> destination;
    destination.reserve(source.size());

    std::copy(source.cbegin(), source.cend(),
              std::back_inserter(destination));

    return 0;
}
