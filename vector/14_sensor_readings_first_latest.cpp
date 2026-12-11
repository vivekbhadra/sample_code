// Example 4.4: First and most recent sensor readings
#include <iomanip>
#include <iostream>
#include <vector>

void reportReadings(const std::vector<double>& readings)
{
    std::cout << "Readings stored: " << readings.size() << '\n';

    if (readings.empty())
    {
        std::cout << "No temperature readings available.\n";
        return;
    }

    const double first{readings.front()};
    const double latest{readings.back()};

    std::cout << std::fixed << std::setprecision(1)
              << "First reading:       " << first << " C\n"
              << "Most recent reading: " << latest << " C\n"
              << "Change since first:  " << std::showpos << latest - first
              << std::noshowpos << " C\n";
}

int main()
{
    std::vector<double> readings{21.4, 21.6, 21.9, 22.1, 22.0,
                                 22.4, 22.7, 22.9, 23.1, 23.0};

    std::cout << "After the initial readings\n";
    reportReadings(readings);

    for (const double reading : {23.4, 23.8, 24.1, 23.9, 24.3})
    {
        readings.push_back(reading);
    }

    std::cout << "\nAfter five more readings\n";
    reportReadings(readings);

    const std::vector<double> noReadings;
    std::cout << "\nBefore the sensor has reported anything\n";
    reportReadings(noReadings);
    return 0;
}
