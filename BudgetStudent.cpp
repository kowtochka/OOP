#include "BudgetStudent.h"

int BudgetStudent::count_ = 0;

BudgetStudent::BudgetStudent(const std::string &name) : Student(name)
{
    ++count_;
}

BudgetStudent::~BudgetStudent()
{
    --count_;
}

std::string BudgetStudent::getStatus() const
{
    return "Budget";
}

int BudgetStudent::getTuition() const
{
    return 0;
}

int BudgetStudent::getCount()
{
    return count_;
}