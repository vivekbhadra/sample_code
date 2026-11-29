#include <iostream>
#include <vector>

void display_readings(const std::vector<double>& readings)
{
    if (readings.empty())
    {
        std::cout << "No temperature readings available.\n";
        return;
    }

    std::cout << "First temperature: " << readings.front() << " C\n"
              << "Latest temperature: " << readings.back() << " C\n"
              << "Temperature difference: "
              << readings.back() - readings.front() << " C\n";
}

int main()
{
    std::vector<double> readings;
    readings.reserve(15);
    display_readings(readings);

    readings = {20.0, 20.5, 21.0, 21.5, 22.0,
                22.5, 23.0, 23.5, 24.0, 24.5};
    display_readings(readings);

    for (const double reading : {25.0, 25.5, 26.0, 26.5, 27.0})
    {
        readings.push_back(reading);
    }

    display_readings(readings);
    return 0;
}
