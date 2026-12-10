#pragma once
#include "HAMZA_Person.h"

class Renter : public Person {
private:
    int totalBookings; 

public:
    Renter() : Person(), totalBookings(0) {}

    Renter(int id, string name, string gender, int age, string phone, string email)
        : Person(id, name, gender, age, phone, email), totalBookings(0) {
    }

    void setTotalBookings(int totalBookings) 
    {
        if (totalBookings >= 0) {
            this->totalBookings = totalBookings;
        }
    }

    int getTotalBookings() const {
        return totalBookings;
    }

    void incrementBookings() {
        totalBookings++;
    }
    void displayInfo() const override {
        cout << "======== This info about Renter's Name: ( " << name << " ) ========\n" << endl;
        cout << "ID             : " << id << endl;
        cout << "Name           : " << name << endl;
        cout << "Gender         : " << gender << endl;
        cout << "Age            : " << age << endl;
        cout << "Phone          : " << phone << endl;
        cout << "Email          : " << email << endl;
        cout << "Total Courts Bookings : *( " << totalBookings <<" )*" << endl;
        cout << "====================================================================\n" << endl;
    }
};