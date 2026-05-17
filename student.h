#ifndef STUDENT_H
#define STUDENT_H

#include <QString>

class Student {
private:
    QString name;
    QString id;
    QString grade;

public:
    Student(const QString &n, const QString &i, const QString &g)
        : name(n), id(i), grade(g) {}

    QString getName() const { return name; }
    QString getId() const { return id; }
    QString getGrade() const { return grade; }
};

#endif
