# 🎾 Padel Court Booking System

A console application written in C++ that connects padel court owners with players. Built by a team of 5 as part of the Object-Oriented Programming course at MUST.

## Features

**Court owners**
- Register and log in
- Add courts with an area and an hourly price
- View their courts and the bookings on them

**Players**
- Register and log in
- Browse courts by area
- Book a court and see the total cost
- View and cancel bookings

Overlapping bookings are rejected, and user input is validated.

## OOP Concepts

| Concept | Where |
|---|---|
| Abstraction | `Person` is an abstract class |
| Inheritance | `Owner` and `Renter` inherit from `Person` |
| Polymorphism | `displayInfo()` is called through `Person*` |
| Encapsulation | Data members are hidden behind getters and setters |

## Project Structure

| File | Responsibility |
|---|---|
| `PadelSystem.h` | Menus and application logic |
| `Person.h`, `Owner.h`, `Renter.h` | Users |
| `PadelCourt.h` | Court data |
| `booking.h` | Bookings and conflict detection |
| `Validation.h` | Input validation |

## Build and Run

Requires a C++20 compiler.

```bash
git clone https://github.com/mahmoudasarr/padel_court_booking_system.git
cd padel_court_booking_system
g++ -std=c++20 main.cpp -o padel
./padel
```

On Windows, run `padel.exe` instead of `./padel`.

With CMake:

```bash
cmake -S . -B build
cmake --build build
```

## Known Limitations

- Data is kept in memory and is lost when the program closes
- Login uses name and email, with no password
- Dates are not validated, so use the `DD-MM-YYYY` format consistently

## Next Steps

- Save data to files
- Add passwords
- Validate dates
