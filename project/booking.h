#pragma once
#include <iostream>
#include <string>
using namespace std;

class Booking {
private:
	// هنا انت كنت مدي قيمة لي الاتربتيس دي واحنا بندي قيم ديفلت عن طريق الديفلت كونستركتر يانجم
	int bookingId, courtId, renterId, ownerId;// <<<<<< زودلك الرقم بتاعالمالك 
	string courtName, renterName, date;
	int startHour, endHour;
	double totalCost;
	bool isCancelled;
	
public:
	Booking() // عملتلك دا
		: bookingId(0), courtId(0), renterId(0),ownerId(0),
		courtName(""), renterName(""), date(""),
		startHour(0), endHour(0), totalCost(0.0), isCancelled(false) {
	}
	// وعدلتلك علي البرمتريزد كونستركتور لانك كنت بتقبل اي ارقام من غير فلديشن 
	Booking(int bookingId, int courtId, int renterId,int ownerId ,string courtName, string renterName,
		string date, int startHour, int endHour, double costPerHour)
		: bookingId(0), courtId(0), renterId(0),ownerId(0),
		courtName(courtName), renterName(renterName), date(date),
		startHour(0), endHour(0), totalCost(0.0), isCancelled(false)
	{

		if (bookingId > 0) this->bookingId = bookingId;
		if (courtId > 0) this->courtId = courtId;
		if (renterId > 0) this->renterId = renterId;
		if (ownerId > 0) this->ownerId = ownerId;  //وضفنا رقم المالك هنا برضو كا فاليديشن يامحسن باشا

		if ( (startHour >= 0 && startHour < 24 )&& (endHour > startHour && endHour <= 24)) {
			this->startHour = startHour;
			this->endHour = endHour;
			if (costPerHour > 0) {
				this->totalCost = (endHour - startHour) * costPerHour;
			}
		}
	}


	int getBookingId() const { return bookingId; }
	int getCourtId() const { return courtId; }
	int getRenterId() const { return renterId; }
	int getOwnerId() const { return ownerId; } // زودتلك دي لاننا هانحتاج الرقم بتاع صاحب الملعب في السرش عن حجوازتها قدام 
	string getCourtName() const { return courtName; }
	string getRenterName() const { return renterName; }
	string getDate() const { return date; }
	int getStartHour() const { return startHour; }
	int getEndHour() const { return endHour; }  ////  <<< مكنتش عامل ريتيرن يامحسن 
	double getTotalCost() const { return totalCost; }
	bool getIsCancelled() const { return isCancelled; }

	bool hasConflict(int newCourtId, string newDate, int newStart, int newEnd) const
	// عدلعتلك في اسم البرمتيرز اللي ككنت باعتها علي شان الكود الناس تعرف تقراها مش كله هايفهم دماغك زي مانا فهمتك يانجم 
	{
    if (isCancelled) {
        return false;
    }
    if (courtId == newCourtId && date == newDate) {
        if (startHour < newEnd && endHour > newStart) // جدع عرفت تحقق الشطر مظبوط دماغ متكلفة يابني اللهم بارك
		{
            return true;
        }
    }
    return false;
}

	void cancelBooking() {
		isCancelled = true;
	}
	// هنا غيرتلك في حتت العرض بس مش فارقه سوا زي مانت كنت عامله او زي كدا مش هاتفرق كتير ياريس
	void displayBookingInfo() const {
		cout << "======== Booking Details (ID: " << bookingId << ") ========\n" << endl;
		cout << "Booking ID   : " << bookingId << endl;
		cout << "Name of Court        : " << courtName << " (ID: " << courtId << ")" << endl;
		cout << "Name of Renter       : " << renterName << " (ID: " << renterId << ")" << endl;
		cout << "Date         : " << date << endl;
		cout << "Time         : From " << startHour << ":00 To " << endHour << ":00" << endl;
		cout << "Total Cost   : " << totalCost << " EGP" << endl;
		if (isCancelled) {
			cout << "Status       : Cancelled" << endl;
		}
		else {
			cout << "Status       : Active" << endl;
		}
		cout << "==========================================================\n" << endl;
	}
};
