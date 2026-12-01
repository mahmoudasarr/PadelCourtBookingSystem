#pragma once
#include "HAMZA_Person.h"

class Renter : public Person {
 private:
  // مش بندي قيم هنا يامحمود لو هاندي قيم ابتدائية اللي هيا الدفلت يبقى هانعمل
  // ديفلت كونستركتور وندي القيم فيها
  int totalBookings;

 public:
  Renter() : Person(), totalBookings(0) {}

  Renter(int id, string name, string gender, int age, string phone,
         string email)
      : Person(id, name, gender, age, phone, email), totalBookings(0) {}

  void setTotalBookings(int totalBookings)
  // عدلتلك حتت البرمتير لاننا عندانا بوينر زيس نقدر نستخدمه
  {
    if (totalBookings >= 0) {
      this->totalBookings = totalBookings;
    }
  }

  int getTotalBookings() const { return totalBookings; }
  // بتزوّد العدّاد بواحد. وبتتنادى في PadelSystem كل ما المستأجر يعمل حجز ناجح:
  void incrementBookings() { totalBookings++; }
  // حتت العرض برضو ظبطهالك بيخث يطبع كل المعلومات و كمان يطبع يعرف اللي بيستخدم
  // الكونسل يقوله ان المعلومات دي بتاعت مين وخليت صورة العرض موحده في اي فنكشن
  // بتعرض معلومات علي شان الاكواد كلها تبقى فورمه واحده في الطباعة
  void displayInfo() const override {
    cout << "======== This info about Renter's Name: ( " << name
         << " ) ========\n"
         << endl;
    cout << "ID             : " << id << endl;
    cout << "Name           : " << name << endl;
    cout << "Gender         : " << gender << endl;
    cout << "Age            : " << age << endl;
    cout << "Phone          : " << phone << endl;
    cout << "Email          : " << email << endl;
    cout << "Total Courts Bookings : *( " << totalBookings << " )*" << endl;
    cout << "=================================================================="
            "==\n"
         << endl;
  }
};