#pragma once
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "HAMZA_Owner.h"
#include "HAMZA_Person.h"
#include "PadelCourt.h"
#include "Renter.h"
#include "Validation.h"
#include "booking.h"

using namespace std;

class PadelSystem {
 private:
  void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif
  }

  void pauseProgram() {
#ifdef _WIN32
    pauseProgram();
#else
    cout << "Press Enter to continue...";
    string line;
    getline(cin, line);
#endif
  }

  vector<Owner> owners;
  vector<Renter> renters;
  vector<PadelCourt> courts;
  vector<Booking> bookings;
  vector<string> areas;

  int nextOwnerId;
  int nextRenterId;
  int nextCourtId;
  int nextBookingId;

  // بترجع رقم المالك جو الفكتور
  int findOwner(string name, string email) {
    for (int i = 0; i < owners.size(); i++) {
      if (owners[i].getName() == name && owners[i].getEmail() == email) {
        return i;
      }
    }
    return -1;
  }

  //  (بترجع مكان المستأجر (index) جوه الـ vector
  int findRenter(string name, string email) {
    for (int i = 0; i < renters.size(); i++) {
      if (renters[i].getName() == name && renters[i].getEmail() == email) {
        return i;
      }
    }
    return -1;
  }

  // دي بتعملي اللوب اللي بتطلعلي قايمة الاماكن لي اليوزر وبتظبط حتت الاختيار
  // بتاعه لو حاجه مش فاهمنها يارجالة قولولي وافهمهلكم في الجرروب
  string chooseArea() {
    cout << "\n=======*** Choose Area ***========\n";
    for (int i = 0; i < areas.size(); i++) {
      cout << (i + 1) << ". " << areas[i] << endl;
    }

    while (true) {
      int choice = Validation::readInt("Enter number of area: ");
      if (choice >= 1 && choice <= areas.size()) {
        return areas[choice - 1];
      }
      cout << "Wrong choice! Choose between 1 and " << areas.size() << ".\n";
    }
  }

  // ================== Creat new Account ==================

  int registerOwner(string name, string email) {
    string gender = Validation::readGender();
    int age = Validation::readAge();
    string phone = Validation::readPhone();

    Owner newOwner(nextOwnerId, name, gender, age, phone, email);
    nextOwnerId++;
    owners.push_back(newOwner);

    cout << "Owner account created successfully! Your ID is: "
         << newOwner.getId() << endl;
    pauseProgram();
    return owners.size() - 1;
  }

  int registerRenter(string name, string email) {
    string gender = Validation::readGender();
    int age = Validation::readAge();
    string phone = Validation::readPhone();

    Renter newRenter(nextRenterId, name, gender, age, phone, email);
    nextRenterId++;
    renters.push_back(newRenter);

    cout << "Renter account created successfully! Your ID is: "
         << newRenter.getId() << endl;
    system("pause");
    return renters.size() - 1;
  }

  // ================== ownerMenu ==================

  void ownerMenu(int ownerIndex) {
    clearScreen();

    cout << "\nWelcome, " << owners[ownerIndex].getName() << "  (^o^)\n";
    int ownerId = owners[ownerIndex].getId();

    int choice = -1;
    while (choice != 0) {
      cout << "\n======== What do you wont to do ?========\n";
      cout << "1. Add New Padel Court\n";
      cout << "2. View My Courts\n";
      cout << "3. View Bookings on My Courts\n";
      cout << "0. Logout\n";
      cout << "============================================\n";

      choice = Validation::readInt("Enter your choice: ");

      if (choice == 1) {
        string area = chooseArea();
        string courtName = Validation::readNonEmpty("Enter Court Name: ");
        double price = 0;

        while (price <= 0) {
          price = Validation::readDouble("Enter Price per Hour (EGP): ");
          if (price <= 0) {
            cout << "Price must be greater than 0!\n";
          }
        }

        PadelCourt newCourt(nextCourtId, courtName, area, price, ownerId,
                            owners[ownerIndex].getName());
        nextCourtId++;
        courts.push_back(newCourt);
        owners[ownerIndex].incrementCourtsCount();

        cout << "Court added successfully! Court ID: " << newCourt.getCourtId()
             << endl;
      } else if (choice == 2) {
        bool found = false;
        for (int i = 0; i < courts.size(); i++) {
          if (courts[i].getOwnerId() == ownerId) {
            courts[i].displayCourtInfo();
            found = true;
          }
        }
        if (!found) {
          cout << "You have no courts yet.\n";
        }
      } else if (choice == 3) {
        bool found = false;
        for (int i = 0; i < bookings.size(); i++) {
          if (bookings[i].getOwnerId() == ownerId) {
            bookings[i].displayBookingInfo();
            found = true;
          }
        }
        if (!found) {
          cout << "No bookings on your courts yet." << endl;
        }
      } else if (choice != 0) {
        cout << "Wrong choice! Try again.\n";
        pauseProgram();
      }
    }
    cout << "Logged out successfully." << endl;
    pauseProgram();
  }

  // ================== renterMenu ==================

  void renterMenu(int renterIndex) {
    clearScreen();
    cout << "\nWelcome, " << renters[renterIndex].getName() << "  (^o^)\n";
    int renterId = renters[renterIndex].getId();

    int choice = -1;
    while (choice != 0) {
      cout << "\n======== What do you wont to do? ========\n";
      cout << "1. Browse Courts & Book\n";
      cout << "2. View My Bookings\n";
      cout << "3. Cancel Booking\n";
      cout << "0. Logout\n";
      cout << "=============================\n";

      choice = Validation::readInt("Enter your choice: ");

      if (choice == 1) {
        string targetArea = chooseArea();
        bool foundCourt = false;

        cout << "\n******  Available Courts in ( " << targetArea << " ) (^^)\n";
        for (int i = 0; i < courts.size(); i++) {
          if (courts[i].getLocation() == targetArea) {
            courts[i].displayCourtInfo();
            foundCourt = true;
          }
        }

        if (!foundCourt) {
          cout << "No courts available in this area yet.\n";
        } else {
          if (Validation::askYesNo(
                  "Do you want to book one of these courts? (y/n): ")) {
            int courtIdToBook = Validation::readInt("Enter Court ID to book: ");

            int courtIndex = -1;
            for (int i = 0; i < courts.size(); i++) {
              if (courts[i].getCourtId() == courtIdToBook &&
                  courts[i].getLocation() == targetArea) {
                courtIndex = i;
                break;
              }
            }

            if (courtIndex != -1) {
              string date =
                  Validation::readNonEmpty("Enter Date (DD-MM-YYYY): ");
              int startHour = Validation::readInt("Enter Start Hour (0-23): ");
              int endHour = Validation::readInt("Enter End Hour (1-24): ");

              if (startHour < 0 || startHour >= 24 || endHour <= startHour ||
                  endHour > 24) {
                cout << "Invalid hours! Start must be (0-23) and End must be "
                        "after Start (up to 24)."
                     << endl;
              } else {
                bool conflict = false;
                for (int i = 0; i < bookings.size(); i++) {
                  if (bookings[i].hasConflict(courtIdToBook, date, startHour,
                                              endHour)) {
                    conflict = true;
                    break;
                  }
                }

                if (conflict) {
                  cout << "Sorry! This court is already booked during this "
                          "time.\n";
                } else {
                  Booking newBooking(nextBookingId, courtIdToBook, renterId,
                                     courts[courtIndex].getOwnerId(),
                                     courts[courtIndex].getCourtName(),
                                     renters[renterIndex].getName(), date,
                                     startHour, endHour,
                                     courts[courtIndex].getCostPerHour());
                  nextBookingId++;
                  bookings.push_back(newBooking);
                  renters[renterIndex].incrementBookings();

                  cout << "Booking confirmed! Booking ID: "
                       << newBooking.getBookingId()
                       << " | Total Cost: " << newBooking.getTotalCost()
                       << " EGP\n";
                }
              }
            } else {
              cout << "Court ID not found in this area!\n";
            }
          }
        }
      } else if (choice == 2) {
        bool found = false;
        for (int i = 0; i < bookings.size(); i++) {
          if (bookings[i].getRenterId() == renterId) {
            bookings[i].displayBookingInfo();
            found = true;
          }
        }
        if (!found) {
          cout << "You have no bookings yet.\n";
        }
      } else if (choice == 3) {
        int bookingIdToCancel =
            Validation::readInt("Enter Booking ID to cancel: ");
        bool found = false;

        for (int i = 0; i < bookings.size(); i++) {
          if (bookings[i].getBookingId() == bookingIdToCancel &&
              bookings[i].getRenterId() == renterId) {
            if (bookings[i].getIsCancelled()) {
              cout << "This booking is already cancelled.\n";
            } else {
              bookings[i].cancelBooking();
              cout << "Booking cancelled successfully.\n";
            }
            found = true;
            break;
          }
        }

        if (!found) {
          cout << "Booking ID not found or it doesn't belong to you.\n";
        }
      } else if (choice != 0) {
        cout << "Wrong choice! Try again.\n";
        pauseProgram();
      }
    }
    cout << "Logged out successfully.\n";
    pauseProgram();
  }

  // ================== (Test Data)  ==================
  void loadTestData() {
    Owner o1(nextOwnerId, "Nasser Khaled", "Male", 19, "01012345678",
             "nasser@gmail.com");
    nextOwnerId++;
    owners.push_back(o1);

    Owner o2(nextOwnerId, "Mostafa Ahmed", "Male", 20, "01112345678",
             "mostafa@gmail.com");
    nextOwnerId++;
    owners.push_back(o2);

    PadelCourt c1(nextCourtId, "October Padel Pro", "6th of October", 350,
                  o1.getId(), o1.getName());
    nextCourtId++;
    courts.push_back(c1);
    owners[0].incrementCourtsCount();

    PadelCourt c2(nextCourtId, "Maadi Smash", "Maadi", 300, o2.getId(),
                  o2.getName());
    nextCourtId++;
    courts.push_back(c2);
    owners[1].incrementCourtsCount();

    Renter r1(nextRenterId, "Hamza Ali", "Male", 21, "01212345678",
              "hamza@gmail.com");
    nextRenterId++;
    renters.push_back(r1);

    Renter r2(nextRenterId, "Mahmoud Adel", "Male", 22, "01512345678",
              "mahmoud@gmail.com");
    nextRenterId++;
    renters.push_back(r2);

    Booking b1(nextBookingId, c1.getCourtId(), r1.getId(), o1.getId(),
               c1.getCourtName(), r1.getName(), "2026-12-01", 18, 20,
               c1.getCostPerHour());
    nextBookingId++;
    bookings.push_back(b1);
    renters[0].incrementBookings();

    Booking b2(nextBookingId, c2.getCourtId(), r2.getId(), o2.getId(),
               c2.getCourtName(), r2.getName(), "2026-12-02", 20, 22,
               c2.getCostPerHour());
    nextBookingId++;
    bookings.push_back(b2);
    renters[1].incrementBookings();
  }

 public:
  PadelSystem()
      : nextOwnerId(1), nextRenterId(1), nextCourtId(1), nextBookingId(1) {
    areas.push_back("6th of October");
    areas.push_back("Sheikh Zayed");
    areas.push_back("Maadi");
    areas.push_back("Nasr City");
    areas.push_back("New Cairo");
    areas.push_back("Hadayek El Ahram");
    areas.push_back("Faisal");
    areas.push_back("Haram");
    areas.push_back("Mokattam");
    areas.push_back("Mohandessin");
    areas.push_back("Dokki");

    loadTestData();
  }

  void run() {
    int choice = -1;
    while (choice != 0) {
      clearScreen();
      cout << "\n================ Welcome to Padel System =============\n";
      cout << "1. Login / Register as Owner\n";
      cout << "2. Login / Register as Renter\n";
      cout << "3. Display All Users \n";  // (Polymorphism)
      cout << "0. Exit Program\n";
      cout << "=========================================================\n";

      choice = Validation::readInt("Enter your choice: ");

      if (choice == 1) {
        string name = Validation::readName();
        string email = Validation::readEmail();

        int index = findOwner(name, email);
        if (index == -1) {
          if (Validation::askYesNo(
                  "Account not found. Create a new Owner account? (y/n): ")) {
            index = registerOwner(name, email);
            ownerMenu(index);
          }
        } else {
          ownerMenu(index);
        }
      } else if (choice == 2) {
        string name = Validation::readName();
        string email = Validation::readEmail();

        int index = findRenter(name, email);
        if (index == -1) {
          if (Validation::askYesNo(
                  "Account not found. Create a new Renter account? (y/n): ")) {
            index = registerRenter(name, email);
            renterMenu(index);
          }
        } else {
          renterMenu(index);
        }
      } else if (choice == 3) {
        vector<Person*> allUsers;
        for (int i = 0; i < owners.size(); i++) {
          allUsers.push_back(&owners[i]);
        }
        for (int i = 0; i < renters.size(); i++) {
          allUsers.push_back(&renters[i]);
        }

        if (allUsers.empty()) {
          cout << "No users registered yet.\n";
        } else {
          for (int i = 0; i < allUsers.size(); i++) {
            allUsers[i]->displayInfo();
          }
        }
        pauseProgram();
      } else if (choice != 0) {
        cout << "Wrong choice! Try again.\n";
        pauseProgram();
      }
    }
    cout << "Thank you for using Padel System. Goodbye! (^o^)\n";
    pauseProgram();
  }
};