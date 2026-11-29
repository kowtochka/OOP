#include <iostream>
#include <vector>
#include "Professor.h"
#include "Course.h"
#include "Student.h"
#include "BudgetStudent.h"
#include "PaidStudent.h"
#include "ForeignStudent.h"

int main()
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

    BudgetStudent alice("Alice", 1500);
    PaidStudent bob("Bob", 200000);
    BudgetStudent gleb("Gleb", 1200);
    ForeignStudent john("John", "USA", 200000);

    alice.enroll(&courseOOP);
    courseOOP.enrollStudent(&alice);
    alice.enroll(&courseMath);
    courseMath.enrollStudent(&alice);

    bob.enroll(&coursePhysics);
    coursePhysics.enrollStudent(&bob);

    gleb.enroll(&courseOOP);
    courseOOP.enrollStudent(&gleb);
    gleb.enroll(&coursePhysics);
    coursePhysics.enrollStudent(&gleb);

    john.enroll(&courseOOP);
    courseOOP.enrollStudent(&john);

    std::cout << "=== Students ===\n";
    std::vector<Student *> all_students = {&alice, &bob, &gleb, &john};

    int total_tuition = 0;
    for (Student *s : all_students)
    {
        std::cout << s->getName() << " (" << s->getStatus()
                  << "), tuition: " << s->getTuition() << "\n";
        total_tuition += s->getTuition();

        for (const Course *c : s->getCourses())
        {
            std::cout << c->getName() << " (Prof. " << c->getProfessor()->getName() << ")\n";
        }
    }

    std::cout << "\n=== Courses ===\n";
    Course *all_courses[] = {&courseOOP, &courseMath, &coursePhysics};
    for (const Course *c : all_courses)
    {
        std::cout << c->getName() << " (Prof. " << c->getProfessor()->getName() << ")\n";
        std::cout << "Topics: " << c->getTopics().size() << "\n";
        for (const std::string &topic : c->getTopics())
        {
            std::cout << " - " << topic << "\n";
        }
        std::cout << "Students: " << c->getStudentCount() << "\n";
        for (const Student *s : c->getStudents())
        {
            std::cout << " - " << s->getName() << "\n";
        }
    }

    std::cout << "\n=== Summary ===\n";
    std::cout << "Total tuition: " << total_tuition << "\n";

    std::cout << "\n=== Scholarships ===\n";
    std::cout << "Alice: " << alice.getScholarship() << "\n";
    std::cout << "Gleb: " << gleb.getScholarship() << "\n";

    int total_scholarship = 0;
    for (Student *s : all_students)
    {
        total_scholarship += s->getScholarship();
    }
    std::cout << "Total scholarship (via base pointer): " << total_scholarship << "\n";

    return 0;
}