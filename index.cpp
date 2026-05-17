#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QHeaderView>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupLayout();
    loadFromFile();
}

MainWindow::~MainWindow() {}

void MainWindow::setupLayout() {
    // تنسيق الواجهة بالكامل (CSS)
    this->setStyleSheet(
        "QMainWindow { background-color: #121212; }"
        "QLabel { color: white; font-weight: bold; font-size: 15px; }"
        "QLineEdit { background-color: #2a2a2a; color: white; border: 1px solid #444; padding: 8px; border-radius: 4px; }"
        "QTableWidget { background-color: #1e1e1e; color: white; border: 1px solid #333; gridline-color: #444; }"
        "QHeaderView::section { background-color: #333; color: white; padding: 5px; border: 1px solid #444; }"
        );

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    // العنوان الرئيسي
    QLabel *title = new QLabel("Student Management System");
    title->setStyleSheet("font-size: 28px; margin-bottom: 20px;");
    mainLayout->addWidget(title, 0, Qt::AlignCenter);

    // منطقة الإدخال
    QGridLayout *inputGrid = new QGridLayout();
    nameInput = new QLineEdit();
    idInput = new QLineEdit();
    gradeInput = new QLineEdit();

    QPushButton *btnAdd = new QPushButton("Add Student");
    btnAdd->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; padding: 10px; border-radius: 5px;");

    QPushButton *btnDelete = new QPushButton("Delete Student");
    btnDelete->setStyleSheet("background-color: #c0392b; color: white; font-weight: bold; padding: 10px; border-radius: 5px;");

    inputGrid->addWidget(new QLabel("Student Name"), 0, 0);
    inputGrid->addWidget(nameInput, 0, 1);
    inputGrid->addWidget(btnAdd, 0, 2);

    inputGrid->addWidget(new QLabel("Student ID"), 1, 0);
    inputGrid->addWidget(idInput, 1, 1);
    inputGrid->addWidget(btnDelete, 1, 2);

    inputGrid->addWidget(new QLabel("Grade:"), 2, 0);
    inputGrid->addWidget(gradeInput, 2, 1);

    mainLayout->addLayout(inputGrid);

    // الجدول
    studentTable = new QTableWidget(0, 3);
    studentTable->setHorizontalHeaderLabels({"Student Name", "Student ID", "Grade"});
    studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    mainLayout->addWidget(studentTable);

    // زر الحفظ في الأسفل يميناً
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    bottomLayout->addStretch();
    QPushButton *btnSave = new QPushButton("Save Records");
    btnSave->setStyleSheet("background-color: #e67e22; color: white; font-weight: bold; padding: 12px 30px; border-radius: 6px;");
    bottomLayout->addWidget(btnSave);

    mainLayout->addLayout(bottomLayout);

    // الربط بين الأزرار والدوال
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::onAddStudent);
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteStudent);
    connect(btnSave, &QPushButton::clicked, this, &MainWindow::onSaveRecords);

    setWindowTitle("Student Management System");
    resize(1000, 700);
}

void MainWindow::onAddStudent() {
    if(nameInput->text().isEmpty() || idInput->text().isEmpty()) return;

    int row = studentTable->rowCount();
    studentTable->insertRow(row);
    studentTable->setItem(row, 0, new QTableWidgetItem(nameInput->text()));
    studentTable->setItem(row, 1, new QTableWidgetItem(idInput->text()));
    studentTable->setItem(row, 2, new QTableWidgetItem(gradeInput->text()));

    nameInput->clear(); idInput->clear(); gradeInput->clear();
}

void MainWindow::onDeleteStudent() {
    studentTable->removeRow(studentTable->currentRow());
}

void MainWindow::onSaveRecords() {
    QFile file("data.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (int i = 0; i < studentTable->rowCount(); ++i) {
            out << studentTable->item(i, 0)->text() << "|"
                << studentTable->item(i, 1)->text() << "|"
                << studentTable->item(i, 2)->text() << "\n";
        }
        file.close();
        QMessageBox::information(this, "Success", "Records Saved Successfully!");
    }
}

void MainWindow::loadFromFile() {
    QFile file("data.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QStringList line = in.readLine().split("|");
            if(line.size() == 3) {
                int row = studentTable->rowCount();
                studentTable->insertRow(row);
                studentTable->setItem(row, 0, new QTableWidgetItem(line[0]));
                studentTable->setItem(row, 1, new QTableWidgetItem(line[1]));
                studentTable->setItem(row, 2, new QTableWidgetItem(line[2]));
            }
        }
        file.close();
    }
}
