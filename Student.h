#pragma once
#include <string>
#include <vector>

class Course;

class Student
{
public:
    explicit Student(const std::string &name);
    virtual ~Student();
    Student(const Student &) = delete;
    Student &operator=(const Student &) = delete;

    void enroll(Course *c);
    const std::string &getName() const;
    const std::vector<Course *> &getCourses() const;
    int getCourseCount() const;

    virtual std::string getStatus() const = 0;
    virtual int getTuition() const = 0;

    static int getCount();
    static std::string getStatusSummary();

private:
    std::string name_;
    std::vector<Course *> courses_;
    static int count_;
};
