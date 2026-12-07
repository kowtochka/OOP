#include "Student.h"
#include "Course.h"
#include "BudgetStudent.h"
#include "PaidStudent.h"

int Student::count_ = 0;

Student::Student(const std::string &name) : name_(name)
{
    ++count_;
}

Student::~Student()
{
    --count_;
}

void Student::enroll(Course *c)
{
    if (c == nullptr)
        return;
    for (Course *existing : courses_)
    {
        if (existing == c)
            return;
    }
    courses_.push_back(c);
}

const std::string &Student::getName() const { return name_; }
const std::vector<Course *> &Student::getCourses() const { return courses_; }
int Student::getCourseCount() const { return static_cast<int>(courses_.size()); }
int Student::getCount() { return count_; }

std::string Student::getStatusSummary()
{
    return "Total students: " + std::to_string(getCount()) +
           " (Budget: " + std::to_string(BudgetStudent::getCount()) +
           ", Paid: " + std::to_string(PaidStudent::getCount()) + ")";
}