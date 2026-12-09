// سبق وقولتلك علي اللحاجات اللي في الكود اللي عازت تغير دا الكود بعد ماظبطها
// سوا بقى كان فلديشن او تعديل في الكود 
#pragma once
#include <iostream>
#include <string>
#include"Validation.h"
using namespace std;

class Person {
protected:
    int id,age;
    string name,gender,phone,email;
   
public:
   
    Person() : id(0), name(""), gender(""), age(0), phone(""), email("") {}

    Person(int id, string name, string gender, int age, string phone, string email)
        : id(0), age(0) {
        setId(id);
        setName(name);
        setGender(gender);
        setAge(age);
        setPhone(phone);
        setEmail(email);
    }

    
    virtual ~Person() {}

 
    void setId(int id) {
        if (id > 0) {
            this->id = id;
        }
    }
    int getId() const { return id; }


    void setName(string name) {
        if (Validation::isValidName(name)) {
            this->name = name;
        }
    }
    string getName() const { return name; }

    void setGender(string gender) {
        if (Validation::isValidGender(gender)) {
            this->gender = gender;
        }
    }
    string getGender() const { return gender; }

    void setAge(int age) {
        if (Validation::isValidAge(age)) {
            this->age = age;
        }
    }
    int getAge() const { return age; }


    void setPhone(string phone) {
        if (Validation::isValidPhone(phone)) {
            this->phone = phone;
        }
    }
    string getPhone() const { return phone; }


    void setEmail(string email) {
        if (Validation::isValidEmail(email)) {
            this->email = email;
        }
    }
    string getEmail() const { return email; }


    
    virtual void displayInfo() const = 0;
};