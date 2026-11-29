#include <limits>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

class Student
{
public:
    Student(const std::string& name, int age, double pocket_money,
            int student_id)
        : name(name), age(age), pocket_money(pocket_money),
          student_id(student_id)
    {
    }

    int get_student_id() const { return student_id; }
    const std::string& get_name() const { return name; }
    int get_age() const { return age; }
    double get_pocket_money() const { return pocket_money; }

private:
    std::string name;
    int age;
    double pocket_money;
    int student_id;
};

void display(const Student& student)
{
    std::cout << "ID: " << student.get_student_id()
              << ", Name: " << student.get_name()
              << ", Age: " << student.get_age()
              << ", Pocket money: " << student.get_pocket_money() << '\n';
}

int main()
{
    std::vector<Student> students;
    students.reserve(20);

    for (int i = 0; i < 20; ++i)
    {
        students.emplace_back("Student " + std::to_string(i + 1),
                              18 + i % 5, 50.0 + i, 1001 + i);
    }

    std::string line;
    while (std::cout << "Enter student index (q to quit): " &&
           std::getline(std::cin, line))
    {
        if (line == "q")
        {
            break;
        }

        std::istringstream input(line);
        long long index = 0;
        char extra;
        if (!(input >> index) || (input >> extra))
        {
            std::cout << "Invalid input. Enter an integer.\n";
            continue;
        }

        try
        {
            // Reject values that cannot be represented by the vector index type.
            if (index < 0 || static_cast<unsigned long long>(index) >
                             std::numeric_limits<std::vector<Student>::size_type>::max())
            {
                throw std::out_of_range("Invalid student index");
            }

            display(students.at(static_cast<std::vector<Student>::size_type>(index)));
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Invalid student index.\n";
        }
    }

    return 0;
}
