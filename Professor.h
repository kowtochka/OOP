#pragma once
#include <string>

class Professor
{
public:
    explicit Professor(const std::string &name);
    ~Professor();
    Professor(const Professor &) = delete;
    Professor &operator=(const Professor &) = delete;

    const std::string &getName() const;
    static int getCount();

private:
    std::string name_;
    static int count_;
};
