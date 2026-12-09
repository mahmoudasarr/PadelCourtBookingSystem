#pragma once
#include "HAMZA_Person.h" //   هنا انت كنت عامل هاشتاج غلط فا عدلت اسامي الكلاسات علي شان البرسون يظهر في الملف دا
// باقي التعديلات كانت بيزد علي البيرسون اساسا يانجم 
class Owner : public Person {
private:
    int courtsCount;

public:
    Owner() : Person(), courtsCount(0) {}

    Owner(int id, string name, string gender, int age, string phone, string email,
        int courtsCounter = 0)
        : Person(id, name, gender, age, phone, email), courtsCount(0) {
        setCourtsCount(courtsCounter);
    }

    void setCourtsCount(int count) {
        if (count >= 0) {
            courtsCount = count;
        }
    }

    int getCourtsCount() const {
        return courtsCount;
    }

    void incrementCourtsCount() {
        courtsCount++;
    }

    void displayInfo() const override {
        cout << "======== This info about Owner's Name: ( " << name << " ) ========\n"<<endl;
        cout << "ID           : " << id << endl;
        cout << "Name         : " << name << endl;
        cout << "Gender       : " << gender << endl;
        cout << "Age          : " << age << endl;
        cout << "Phone        : " << phone << endl;
        cout << "Email        : " << email << endl;
        cout << "Courts Count : " << courtsCount << endl;
        cout << "===================================================================\n"<<endl;
    }
};