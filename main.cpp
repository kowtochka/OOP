#include <iostream>
#include <vector>
#include "Professor.h"
#include "Course.h"
#include "Student.h"
#include "BudgetStudent.h"
#include "PaidStudent.h"

int main()
{
    std::cout << "= Before =\n";
    std::cout << "Professors: " << Professor::getCount() << "\n";
    std::cout << "Courses: " << Course::getCount() << "\n";
    std::cout << Student::getStatusSummary() << "\n";

    {
        Professor prof1("Ivanov");
        Professor prof2("Petrova");

        Course courseOOP("OOP", &prof1);
        Course courseMath("Math", &prof2);
        Course coursePhysics("Physics", &prof1);

        courseOOP.addTopic("Classes and objects");
        courseOOP.addTopic("Constructors");
        courseOOP.addTopic("Rule of three");

        courseMath.addTopic("Limits");
        courseMath.addTopic("Derivatives");

        coursePhysics.addTopic("Mechanics");
        coursePhysics.addTopic("Thermodynamics");
        coursePhysics.addTopic("Electromagnetism");

        BudgetStudent alice("Alice");
        PaidStudent bob("Bob", 200000);
        BudgetStudent ivan("Ivan");

        alice.enroll(&courseOOP);
        courseOOP.enrollStudent(&alice);
        alice.enroll(&courseMath);
        courseMath.enrollStudent(&alice);

        bob.enroll(&coursePhysics);
        coursePhysics.enrollStudent(&bob);

        ivan.enroll(&courseOOP);
        courseOOP.enrollStudent(&ivan);
        ivan.enroll(&coursePhysics);
        coursePhysics.enrollStudent(&ivan);

        std::cout << "\n= Inside scope =\n";
        std::cout << "Professors: " << Professor::getCount() << "\n";
        std::cout << "Courses: " << Course::getCount() << "\n";
        std::cout << Student::getStatusSummary() << "\n";

        std::vector<Student *> all = {&alice, &bob, &ivan};

        std::cout << "\n= Students =\n";
        int total_tuition = 0;
        for (Student *s : all)
        {
            std::cout << s->getName() << " (" << s->getStatus()
                      << "), tuition: " << s->getTuition() << "\n";
            total_tuition += s->getTuition();
            for (const Course *c : s->getCourses())
            {
                std::cout << c->getName() << " (Prof. " << c->getProfessor()->getName() << ")\n";
            }
        }

        std::cout << "\n= Courses =\n";
        std::vector<Course *> courses = {&courseOOP, &courseMath, &coursePhysics};
        for (const Course *c : courses)
        {
            std::cout << c->getName() << " (Prof. " << c->getProfessor()->getName() << ")\n";
            std::cout << "Topics: " << c->getTopics().size() << "\n";
            for (const std::string &t : c->getTopics())
            {
                std::cout << " - " << t << "\n";
            }
            std::cout << "Students: " << c->getStudentCount() << "\n";
            for (const Student *s : c->getStudents())
            {
                std::cout << " - " << s->getName() << "\n";
            }
        }

        std::cout << "\n= Tuition summary =\n";
        std::cout << "Total: " << total_tuition << "\n";
    }

    std::cout << "\n= After scope =\n";
    std::cout << "Professors: " << Professor::getCount() << "\n";
    std::cout << "Courses: " << Course::getCount() << "\n";
    std::cout << Student::getStatusSummary() << "\n";

    BudgetStudent extra("Extra");
    std::cout << "\n= One more student =\n";
    std::cout << Student::getStatusSummary() << "\n";

    return 0;
}