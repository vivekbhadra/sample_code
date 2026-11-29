#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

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

class StudentRecords
{
public:
    StudentRecords()
    {
        students.reserve(20);
        for (int i = 0; i < 20; ++i)
            students.emplace_back("Student " + std::to_string(i + 1),
                                  18 + i % 5, 50.0 + i, 1001 + i);
    }

    void lookup(int id)
    {
        if (cache_valid && students[cached_index].get_student_id() == id)
        {
            std::cout << "Cache hit\n";
            display(students[cached_index]);
            return;
        }

        auto it = find_student(id);
        if (it == students.end())
        {
            std::cout << "Student not found.\n";
            return;
        }

        cached_index = static_cast<std::vector<Student>::size_type>(
            it - students.begin());
        cache_valid = true;
        display(*it);
    }

    void remove_student(int id)
    {
        auto it = find_student(id);
        if (it == students.end())
        {
            std::cout << "Student not found.\n";
            return;
        }

        students.erase(it);
        cache_valid = false;
        display_all();
    }

    void remove_range(long long first, long long last)
    {
        if (first < 0 || last < first ||
            static_cast<unsigned long long>(last) >= students.size())
        {
            std::cout << "Invalid index range.\n";
            return;
        }

        using difference_type = std::vector<Student>::difference_type;
        students.erase(students.begin() + static_cast<difference_type>(first),
                       students.begin() + static_cast<difference_type>(last) + 1);
        cache_valid = false;
        display_all();
    }

    void display_all() const
    {
        for (const auto& student : students)
            display(student);
        std::cout << "Number of students: " << students.size() << '\n';
    }

private:
    std::vector<Student>::iterator find_student(int id)
    {
        return std::find_if(students.begin(), students.end(),
                            [id](const Student& student)
                            {
                                return student.get_student_id() == id;
                            });
    }

    std::vector<Student> students;
    std::vector<Student>::size_type cached_index = 0;
    bool cache_valid = false;
};

int main()
{
    StudentRecords records;
    records.display_all();

    std::string line;
    while (std::cout << "1: Lookup, 2: Remove by ID, 3: Remove range, q: Quit\n" &&
           std::getline(std::cin, line))
    {
        if (line == "q")
            break;

        if (line == "1" || line == "2")
        {
            const bool lookup = line == "1";
            std::cout << "Enter student ID: ";
            if (!std::getline(std::cin, line))
                break;
            std::istringstream input(line);
            int id;
            char extra;
            if (!(input >> id) || (input >> extra))
            {
                std::cout << "Invalid student ID.\n";
                continue;
            }
            if (lookup)
                records.lookup(id);
            else
                records.remove_student(id);
        }
        else if (line == "3")
        {
            std::cout << "Enter first and last indices (inclusive): ";
            if (!std::getline(std::cin, line))
                break;
            std::istringstream input(line);
            long long first, last;
            char extra;
            if (!(input >> first >> last) || (input >> extra))
            {
                std::cout << "Invalid input.\n";
                continue;
            }
            records.remove_range(first, last);
        }
        else
            std::cout << "Invalid choice.\n";
    }
    return 0;
}
