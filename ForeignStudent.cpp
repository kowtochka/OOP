#include "ForeignStudent.h"

ForeignStudent::ForeignStudent(const std::string &name, const std::string &country, int baseTuition)
    : Student(name), country_(country), tuition_(baseTuition * 3 / 2) {}

std::string ForeignStudent::getStatus() const
{
    return "Foreign";
}

int ForeignStudent::getTuition() const
{
    return tuition_;
}

const std::string &ForeignStudent::getCountry() const
{
    return country_;
}