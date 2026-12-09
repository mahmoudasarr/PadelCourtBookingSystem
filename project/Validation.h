// دا كلاس الفلديشن يارجاله 
// بيتاكد من الاسم ورقم التلفون والايميل وكل حاجه نقدر نستخدمها في  تسجيل الدخول لو حد مش فاهم فانكشن معينة يبلغني 
#pragma once
#include <iostream>
#include <string>
using namespace std;
// الكلاس دا بيكون يوتيلتي كلاس اللي هو كلاس خدمي بستخدمه في حاجات الفلديشن بس ومكش بكريت منه اي اوبجكت وبستخدمه بي استخدام استتك 
// طلعا محسن عارف دا الكلام لي باقي التيم انا لي عملته استتك لاني مش هااجبر اكريت اوبجكت فا لما يكون استتك انا بستخدمها عن طريق الكلاس نفسه 
class Validation {
public:
   


    static bool isValidName(string name) {
        if (name.length() < 3) return false;

        for (int i = 0; i < name.length(); i++) {
            char c = name[i];
            bool isSmall = (c >= 'a' && c <= 'z');
            bool isCapital = (c >= 'A' && c <= 'Z');
            bool isSpace = (c == ' ');

            if (!isSmall && !isCapital && !isSpace) {
                return false;
            }
        }
        return true;
    }








    static bool isValidAge(int age) {
        if (age >= 12 && age <= 90) {
            return true;
        }
        return false;
    }








    static bool isValidPhone(string phone) {
        if (phone.length() != 11) return false;

        if (phone[0] != '0' || phone[1] != '1') return false;
        if (phone[2] != '0' && phone[2] != '1' && phone[2] != '2' && phone[2] != '5') {
            return false;
        }
        for (int i = 0; i < phone.length(); i++) {
            if (phone[i] < '0' || phone[i] > '9') {
                return false;
            }
        }
        return true;
    }









    static bool isValidGender(string gender) {
        if (gender == "Male" || gender == "male" ||
            gender == "Female" || gender == "female") {
            return true;
        }
        return false;
    }









    static bool isValidEmail(string email) {
        bool hasAt = false;
        bool hasDot = false;

        for (int i = 0; i < email.length(); i++) {
            if (email[i] == ' ') return false; // ممنوع مسافات
            if (email[i] == '@') hasAt = true;
            if (email[i] == '.') hasDot = true;
        }

        if (hasAt && hasDot && email.length() >= 6) {
            return true;
        }
        return false;
    }









    static string readName() {
        string name;
        while (true) {
            cout << "Enter Full Name (English letters only, min 3 letters): ";
            getline(cin, name);

            if (isValidName(name)) {
                return name;
            }
            cout << "Wrong name! Use letters only (Example: Nasser Khaled)\n";
        }
    }









    static int readAge() {
        string input;
        while (true) {
            cout << "Enter Age (from 12 to 90): ";
            getline(cin, input);

            bool isNumber = (input.length() >= 1 && input.length() <= 3);
            for (int i = 0; i < input.length(); i++) {
                if (input[i] < '0' || input[i] > '9') {
                    isNumber = false;
                }
            }

            if (isNumber) {
                int age = stoi(input); 
                if (isValidAge(age)) {
                    return age;
                }
            }

            cout << "Wrong age! Please enter a number between 12 and 90.\n";
        }
    }









    static string readPhone() {
        string phone;
        while (true) {
            cout << "Enter Egyptian Phone (11 digits, starts with 010 / 011 / 012 / 015): ";
            getline(cin, phone);

            if (isValidPhone(phone)) {
                return phone;
            }
            cout << "Wrong phone! Example: 01012345678\n";
        }
    }








    static string readGender() {
        string input;
        while (true) {
            cout << "Choose Gender:\n";
            cout << "  1 - Male\n";
            cout << "  2 - Female\n";
            cout << "Type 1, 2, or write (Male / Female): ";
            getline(cin, input);

            if (input == "1" || input == "Male" || input == "male") {
                return "Male";
            }
            if (input == "2" || input == "Female" || input == "female") {
                return "Female";
            }
            cout << "Wrong choice! Enter 1 for Male or 2 for Female.\n";
        }
    }










    static string readEmail() {
        string email;
        while (true) {
            cout << "Enter Email (Example: name@gmail.com): ";
            getline(cin, email);

            if (isValidEmail(email)) {
                return email;
            }
            cout << "Wrong email! Must contain '@' and '.' without spaces.\n";
        }
    }









    static int readInt(string message) {
        string input;
        while (true) {
            cout << message;
            getline(cin, input);

            bool isNumber = (input.length() >= 1 && input.length() <= 9);
            for (int i = 0; i < input.length(); i++) {
                if (input[i] < '0' || input[i] > '9') {
                    isNumber = false;
                }
            }

            if (isNumber) {
                return stoi(input);
            }
            cout << "Wrong input! Please enter a valid number.\n";
        }
    }

 






    static double readDouble(string message) {
        string input;
        while (true) {
            cout << message;
            getline(cin, input);

            bool isNumber = (input.length() >= 1 && input.length() <= 10);
            int dots = 0;

            for (int i = 0; i < input.length(); i++) {
                if (input[i] == '.') {
                    dots++;
                }
                else if (input[i] < '0' || input[i] > '9') {
                    isNumber = false;
                }
            }

            if (dots > 1 || input == ".") {
                isNumber = false;
            }

            if (isNumber) {
                return stod(input);
            }
            cout << "Wrong input! Please enter a valid price.\n";
        }
    }








    
    static bool askYesNo(string message) {
        string answer;
        while (true) {
            cout << message;
            getline(cin, answer);

            if (answer == "Y" ||answer=="y" || answer == "yes" || answer == "Yes" || answer == "YES") return true;
            if (answer == "N" ||answer=="n" || answer == "no" || answer == "No" || answer == "NO") return false;

            cout << "Wrong input! Please enter yes or no : ";
        }
    }










    static string readNonEmpty(string message) {
        string input;
        while (true) {
            cout << message;
            getline(cin, input);

            bool hasText = false;
            for (int i = 0; i < input.length(); i++) {
                if (input[i] != ' ') {
                    hasText = true;
                }
            }

            if (hasText) {
                return input;
            }
            cout << "Input cannot be empty! Try again.\n";
        }
    }



};