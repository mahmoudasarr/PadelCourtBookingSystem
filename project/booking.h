#pragma once
#include <iostream>
#include <string>
using namespace std;

class Booking {
private:
	int bookingId, courtId, renterId, ownerId;
	string courtName, renterName, date;
	int startHour, endHour;
	double totalCost;
	bool isCancelled;
	
public:
	Booking()
		: bookingId(0), courtId(0), renterId(0),ownerId(0),
		courtName(""), renterName(""), date(""),
		startHour(0), endHour(0), totalCost(0.0), isCancelled(false) {
	}
	Booking(int bookingId, int courtId, int renterId,int ownerId ,string courtName, string renterName,
		string date, int startHour, int endHour, double costPerHour)
		: bookingId(0), courtId(0), renterId(0),ownerId(0),
		courtName(courtName), renterName(renterName), date(date),
		startHour(0), endHour(0), totalCost(0.0), isCancelled(false)
	{

		if (bookingId > 0) this->bookingId = bookingId;
		if (courtId > 0) this->courtId = courtId;
		if (renterId > 0) this->renterId = renterId;
		if (ownerId > 0) this->ownerId = ownerId;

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
	int getOwnerId() const { return ownerId; }
	string getCourtName() const { return courtName; }
	string getRenterName() const { return renterName; }
	string getDate() const { return date; }
	int getStartHour() const { return startHour; }
	int getEndHour() const { return endHour; }
	double getTotalCost() const { return totalCost; }
	bool getIsCancelled() const { return isCancelled; }

	bool hasConflict(int newCourtId, string newDate, int newStart, int newEnd) const
	{
    if (isCancelled) {
        return false;
    }
    if (courtId == newCourtId && date == newDate) {
        if (startHour < newEnd && endHour > newStart)
		{
            return true;
        }
    }
    return false;
}

	void cancelBooking() {
		isCancelled = true;
	}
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
