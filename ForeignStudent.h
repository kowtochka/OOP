#pragma once
#include "Student.h"

class ForeignStudent : public Student
{
public:
    ForeignStudent(const std::string &name, const std::string &country, int baseTuition = 200000);
    std::string getStatus() const override;
    int getTuition() const override;
    const std::string &getCountry() const;

private:
    std::string country_;
    int tuition_;
};
