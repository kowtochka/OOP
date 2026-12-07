#pragma once
#include "Student.h"

class BudgetStudent : public Student
{
public:
    explicit BudgetStudent(const std::string &name);
    ~BudgetStudent();
    BudgetStudent(const BudgetStudent &) = delete;
    BudgetStudent &operator=(const BudgetStudent &) = delete;

    std::string getStatus() const override;
    int getTuition() const override;
    static int getCount();

private:
    static int count_;
};
