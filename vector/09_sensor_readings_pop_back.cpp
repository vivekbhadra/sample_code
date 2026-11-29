#include <iostream>
#include <string>
#include <vector>

void display_readings(const std::vector<double>& readings)
{
    if (readings.empty())
        std::cout << "No temperature readings available.\n";
    else
        std::cout << "Latest temperature: " << readings.back() << " C\n";

    std::cout << "Number of readings: " << readings.size() << '\n';
}

int main()
{
    std::vector<double> readings = {20.0, 20.5, 21.0, 21.5, 22.0,
                                    22.5, 23.0, 23.5, 24.0, 24.5};
    readings.push_back(100.0); // Incorrect reading.
    readings.pop_back();
    display_readings(readings);

    std::string choice;
    while (std::cout << "Discard latest reading (y/n)? " &&
           std::getline(std::cin, choice) && choice == "y")
    {
        if (!readings.empty())
            readings.pop_back();

        display_readings(readings);
    }

    return 0;
}
