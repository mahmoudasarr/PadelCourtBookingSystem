// كنت عايزك يامحمود تبعت كل كلاس في ملف دوت اتش احسن انت بعت كله فوق المين واعملت كلاسات مكنتش محتاجه لان حمزه عملها اساسا
// الكمنت دا برضو اعتبرني كتبتهلولك في كود المستاجر
#pragma once
#include <iostream>
#include <string>
using namespace std;

class PadelCourt {
private:
    int courtId,ownerId;
    string courtName,location, ownerName;
    double costPerHour;
    bool isAvailable;

public:
    // عملتلك الكونستركتور بالانشليزر ليست بدل ما تدي قيم جوه القوسين 
    //علي شان الكود كله يبقى شبه بعضه يادولي
    PadelCourt()
        : courtId(0), courtName(""), location(""), costPerHour(0), ownerId(0), ownerName(""), isAvailable(true) {
    }
    // هنا برضو ظبطتلك الانشليزر ليست وصفرت الارقام الاول عشان الجاربدج فاليو وناديت السيترز تحمي الايدي والتكلفة
    PadelCourt(int courtId, string courtName, string location, double costPerHour, int ownerId, string ownerName)
        : courtId(0), courtName(courtName), location(location), costPerHour(0), ownerId(0), ownerName(ownerName), isAvailable(true) {
        setCourtId(courtId);
        setCostPerHour(costPerHour);
        setOwnerId(ownerId);
    }

 // باقي الجود عدلتلك في حاجات فيه هاقولهلك في الفويس اللي هايجيلك علي الجروب 

    void setCourtId(int courtId) {
        if (courtId > 0) {
            this->courtId = courtId;
        }
    }

    void setOwnerId(int ownerId) {
        if (ownerId > 0) {
            this->ownerId = ownerId;
        }
    }

    void setCostPerHour(double costPerHour) {
        if (costPerHour > 0) {
            this->costPerHour = costPerHour;
        }
    }

    void setIsAvailable(bool isAvailable) {
        this->isAvailable = isAvailable;
    }

  
    int getCourtId() const { return courtId; }
    int getOwnerId() const { return ownerId; }
    string getCourtName() const { return courtName; }
    string getLocation() const { return location; }
    double getCostPerHour() const { return costPerHour; }
    string getOwnerName() const { return ownerName; }
    bool getIsAvailable() const { return isAvailable; }

    void displayCourtInfo() const {
        cout << "======== This info about Court: ( " << courtName << " ) ========\n" << endl;
        cout << "Court ID              : " << courtId << endl;
        cout << "Court Name            : " << courtName << endl;
        cout << "Court Location        : " << location << endl;
        cout << "Court Price per Hour  : " << costPerHour << " EGP" << endl;
        cout << "Owner's Name of Court : " << ownerName << endl;
        if (isAvailable) {
            cout << "Status         : Available" << endl;
        }
        else {
            cout << "Status         : Not Available" << endl;
        }
        cout << "================================================================\n" << endl;
    }
};