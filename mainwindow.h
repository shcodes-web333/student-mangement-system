#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include "student.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddStudent();
    void onDeleteStudent();
    void onSaveRecords();

private:
    QLineEdit *nameInput, *idInput, *gradeInput;
    QTableWidget *studentTable;

    void setupLayout();
    void loadFromFile();
};

#endif
