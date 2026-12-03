#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <exception>
#include <memory>
#include <algorithm>

// -------------------------------------------------------------
// Structure: Configuration
// -------------------------------------------------------------
struct SystemConfig {
    std::string currency = "USD";
    int maxBookingLimitPerFlight = 100;
};

// -------------------------------------------------------------
// Custom Exception: ReservationException
// -------------------------------------------------------------
class ReservationException : public std::exception {
private:
    std::string message;
public:
    explicit ReservationException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// -------------------------------------------------------------
// Component Class: DateTime
// -------------------------------------------------------------
class DateTime {
private:
    std::string date; // Format: YYYY-MM-DD
    std::string time; // Format: HH:MM

public:
    DateTime() : date("2026-01-01"), time("12:00") {}
    DateTime(std::string d, std::string t) : date(d), time(t) {}

    std::string getDate() const { return date; }
    std::string getTime() const { return time; }

    void setDate(const std::string& d) { this->date = d; }
    void setTime(const std::string& t) { this->time = t; }

    std::string toString() const {
        return date + " " + time;
    }
};

// -------------------------------------------------------------
// Abstract Base Class: Person
// -------------------------------------------------------------
class Person {
protected:
    std::string id;
    std::string name;
    std::string contactNumber;

public:
    Person() : id(""), name(""), contactNumber("") {}
    Person(std::string pId, std::string pName, std::string pContact)
        : id(pId), name(pName), contactNumber(pContact) {}

    virtual ~Person() {}

    std::string getId() const { return id; }
    std::string getName() const { return name; }
    std::string getContactNumber() const { return contactNumber; }

    void setId(const std::string& id) { this->id = id; }
    void setName(const std::string& name) { this->name = name; }
    void setContactNumber(const std::string& contact) { this->contactNumber = contact; }

    // Pure virtual function demonstrating dynamic polymorphism
    virtual void displayDetails() const = 0;
};

// -------------------------------------------------------------
// Derived Class: Passenger (Inherits from Person)
// -------------------------------------------------------------
class Passenger : public Person {
private:
    std::string passportNumber;

public:
    Passenger() : Person(), passportNumber("") {}
    Passenger(std::string pId, std::string pName, std::string pContact, std::string passport)
        : Person(pId, pName, pContact), passportNumber(passport) {}

    std::string getPassportNumber() const { return passportNumber; }
    void setPassportNumber(const std::string& passport) { this->passportNumber = passport; }

    // Function Overriding
    void displayDetails() const override {
        std::cout << "Passenger ID   : " << id << "\n"
                  << "Name           : " << name << "\n"
                  << "Contact        : " << contactNumber << "\n"
                  << "Passport No.   : " << passportNumber << "\n";
    }
};

// -------------------------------------------------------------
// Class: Flight
// -------------------------------------------------------------
class Flight {
private:
    std::string flightNumber;
    std::string origin;
    std::string destination;
    DateTime schedule;
    double fare;
    int capacity;
    int availableSeats;

public:
    Flight() : flightNumber(""), origin(""), destination(""), fare(0.0), capacity(0), availableSeats(0) {}
    Flight(std::string fNum, std::string orig, std::string dest, DateTime sched, double f, int cap)
        : flightNumber(fNum), origin(orig), destination(dest), schedule(sched), fare(f), capacity(cap), availableSeats(cap) {}

    // Copy Constructor
    Flight(const Flight& other) {
        this->flightNumber = other.flightNumber;
        this->origin = other.origin;
        this->destination = other.destination;
        this->schedule = other.schedule;
        this->fare = other.fare;
        this->capacity = other.capacity;
        this->availableSeats = other.availableSeats;
    }

    std::string getFlightNumber() const { return flightNumber; }
    std::string getOrigin() const { return origin; }
    std::string getDestination() const { return destination; }
    DateTime getSchedule() const { return schedule; }
    double getFare() const { return fare; }
    int getCapacity() const { return capacity; }
    int getAvailableSeats() const { return availableSeats; }

    bool bookSeat() {
        if (availableSeats > 0) {
            availableSeats--;
            return true;
        }
        return false;
    }

    void cancelSeat() {
        if (availableSeats < capacity) {
            availableSeats++;
        }
    }

    void setAvailableSeats(int seats) {
        if (seats <= capacity && seats >= 0) {
            this->availableSeats = seats;
        }
    }

    // Operator Overloading for display
    friend std::ostream& operator<<(std::ostream& os, const Flight& f) {
        os << std::left << std::setw(10) << f.flightNumber
           << std::setw(14) << f.origin
           << std::setw(14) << f.destination
           << std::setw(18) << f.schedule.toString()
           << std::setw(10) << f.fare
           << std::setw(8) << f.availableSeats << "/" << f.capacity;
        return os;
    }
};

// -------------------------------------------------------------
// Component / Related Class: Ticket
// -------------------------------------------------------------
class Ticket {
private:
    std::string ticketId;
    std::string passengerName;
    std::string flightNumber;
    std::string route;
    std::string dateTimeStr;
    double price;
    std::string status;

public:
    Ticket() : ticketId(""), passengerName(""), flightNumber(""), route(""), dateTimeStr(""), price(0.0), status("PENDING") {}
    Ticket(std::string tId, std::string pName, std::string fNum, std::string r, std::string dt, double pr, std::string st)
        : ticketId(tId), passengerName(pName), flightNumber(fNum), route(r), dateTimeStr(dt), price(pr), status(st) {}

    std::string getTicketId() const { return ticketId; }

    // Friend Function for printing ticket board
    friend std::ostream& operator<<(std::ostream& os, const Ticket& t) {
        os << "==========================================\n";
        os << "               BOARDING TICKET            \n";
        os << "==========================================\n";
        os << " Ticket ID       : " << t.ticketId << "\n";
        os << " Passenger Name  : " << t.passengerName << "\n";
        os << " Flight Number   : " << t.flightNumber << "\n";
        os << " Route           : " << t.route << "\n";
        os << " Departure Time  : " << t.dateTimeStr << "\n";
        os << " Fare Paid       : $" << std::fixed << std::setprecision(2) << t.price << "\n";
        os << " Status          : " << t.status << "\n";
        os << "==========================================\n";
        return os;
    }
};

// -------------------------------------------------------------
// Class: Reservation (Composition & Association)
// -------------------------------------------------------------
class Reservation {
private:
    std::string bookingId;
    Passenger passenger;
    Flight flight;
    std::string status; // "CONFIRMED", "CANCELLED"
    Ticket ticket;

    // Static counter for booking IDs
    static int reservationCounter;

public:
    Reservation() : bookingId(""), status("INACTIVE") {}

    Reservation(const Passenger& p, const Flight& f)
        : passenger(p), flight(f), status("CONFIRMED") {
        reservationCounter++;
        std::stringstream ss;
        ss << "RES" << std::setw(4) << std::setfill('0') << reservationCounter;
        this->bookingId = ss.str();

        std::string route = f.getOrigin() + " -> " + f.getDestination();
        std::string tId = "TCK" + std::to_string(reservationCounter);
        ticket = Ticket(tId, p.getName(), f.getFlightNumber(), route, f.getSchedule().toString(), f.getFare(), status);
    }

    // Overloaded constructor for restoring from file
    Reservation(std::string bId, const Passenger& p, const Flight& f, std::string st)
        : bookingId(bId), passenger(p), flight(f), status(st) {
        std::string route = f.getOrigin() + " -> " + f.getDestination();
        std::string tId = "TCK" + bId.substr(std::min((size_t)3, bId.length()));
        ticket = Ticket(tId, p.getName(), f.getFlightNumber(), route, f.getSchedule().toString(), f.getFare(), status);
    }

    std::string getBookingId() const { return bookingId; }
    std::string getStatus() const { return status; }
    Passenger getPassenger() const { return passenger; }
    Flight getFlight() const { return flight; }
    Ticket getTicket() const { return ticket; }

    void cancel() {
        status = "CANCELLED";
        std::string route = flight.getOrigin() + " -> " + flight.getDestination();
        ticket = Ticket(ticket.getTicketId(), passenger.getName(), flight.getFlightNumber(), route, flight.getSchedule().toString(), flight.getFare(), "CANCELLED");
    }

    // Operator Overloading for comparison
    bool operator==(const std::string& searchId) const {
        return this->bookingId == searchId;
    }

    static void setCounter(int val) { reservationCounter = val; }
    static int getCounter() { return reservationCounter; }
};

int Reservation::reservationCounter = 1000;

// -------------------------------------------------------------
// Template: Generic Repository
// -------------------------------------------------------------
template <typename T>
class Repository {
private:
    std::vector<T> items;
public:
    void add(const T& item) { items.push_back(item); }
    std::vector<T>& getAll() { return items; }
    const std::vector<T>& getAll() const { return items; }
    size_t size() const { return items.size(); }
    void clear() { items.clear(); }
};

// -------------------------------------------------------------
// Utility Class: FileManager
// -------------------------------------------------------------
class FileManager {
public:
    static void saveFlights(const std::vector<Flight>& flights, const std::string& filename = "flights.txt") {
        std::ofstream out(filename);
        if (!out) return;
        for (const auto& f : flights) {
            out << f.getFlightNumber() << ","
                << f.getOrigin() << ","
                << f.getDestination() << ","
                << f.getSchedule().getDate() << ","
                << f.getSchedule().getTime() << ","
                << f.getFare() << ","
                << f.getCapacity() << ","
                << f.getAvailableSeats() << "\n";
        }
        out.close();
    }

    static std::vector<Flight> loadFlights(const std::string& filename = "flights.txt") {
        std::vector<Flight> list;
        std::ifstream in(filename);
        if (!in) return list;

        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string fNum, orig, dest, d, t, fareStr, capStr, availStr;

            std::getline(ss, fNum, ',');
            std::getline(ss, orig, ',');
            std::getline(ss, dest, ',');
            std::getline(ss, d, ',');
            std::getline(ss, t, ',');
            std::getline(ss, fareStr, ',');
            std::getline(ss, capStr, ',');
            std::getline(ss, availStr, ',');

            if (!fNum.empty()) {
                Flight fl(fNum, orig, dest, DateTime(d, t), std::stod(fareStr), std::stoi(capStr));
                fl.setAvailableSeats(std::stoi(availStr));
                list.push_back(fl);
            }
        }
        in.close();
        return list;
    }

    static void saveReservations(const std::vector<Reservation>& reservations, const std::string& filename = "reservations.txt") {
        std::ofstream out(filename);
        if (!out) return;
        for (const auto& r : reservations) {
            Passenger p = r.getPassenger();
            Flight f = r.getFlight();
            out << r.getBookingId() << ","
                << p.getId() << ","
                << p.getName() << ","
                << p.getContactNumber() << ","
                << p.getPassportNumber() << ","
                << f.getFlightNumber() << ","
                << r.getStatus() << "\n";
        }
        out.close();
    }

    static std::vector<Reservation> loadReservations(const std::vector<Flight>& currentFlights, const std::string& filename = "reservations.txt") {
        std::vector<Reservation> list;
        std::ifstream in(filename);
        if (!in) return list;

        std::string line;
        int maxIdNum = 1000;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string bId, pId, pName, pContact, passNo, fNum, status;

            std::getline(ss, bId, ',');
            std::getline(ss, pId, ',');
            std::getline(ss, pName, ',');
            std::getline(ss, pContact, ',');
            std::getline(ss, passNo, ',');
            std::getline(ss, fNum, ',');
            std::getline(ss, status, ',');

            Passenger p(pId, pName, pContact, passNo);
            Flight matchedFlight;
            bool found = false;
            for (const auto& f : currentFlights) {
                if (f.getFlightNumber() == fNum) {
                    matchedFlight = f;
                    found = true;
                    break;
                }
            }

            if (found) {
                list.push_back(Reservation(bId, p, matchedFlight, status));
                try {
                    int num = std::stoi(bId.substr(3));
                    if (num > maxIdNum) maxIdNum = num;
                } catch (...) {}
            }
        }
        Reservation::setCounter(maxIdNum);
        in.close();
        return list;
    }
};

// -------------------------------------------------------------
// Controller Class: AirlineSystem
// -------------------------------------------------------------
class AirlineSystem {
private:
    Repository<Flight> flightRepo;
    Repository<Reservation> reservationRepo;
    SystemConfig config;

    void seedDefaultFlights() {
        flightRepo.add(Flight("PK-301", "ISLAMABAD", "KARACHI", DateTime("2026-11-01", "09:30"), 120.0, 5));
        flightRepo.add(Flight("PK-302", "LAHORE", "ISLAMABAD", DateTime("2026-11-01", "14:15"), 85.0, 4));
        flightRepo.add(Flight("EK-612", "ISLAMABAD", "DUBAI", DateTime("2026-11-02", "22:00"), 340.0, 3));
        flightRepo.add(Flight("BA-125", "LAHORE", "LONDON", DateTime("2026-11-05", "03:45"), 780.0, 2));
        FileManager::saveFlights(flightRepo.getAll());
    }

public:
    AirlineSystem() {
        std::vector<Flight> loadedFlights = FileManager::loadFlights();
        if (loadedFlights.empty()) {
            seedDefaultFlights();
        } else {
            for (const auto& f : loadedFlights) flightRepo.add(f);
        }

        std::vector<Reservation> loadedReservations = FileManager::loadReservations(flightRepo.getAll());
        for (const auto& r : loadedReservations) reservationRepo.add(r);
    }

    ~AirlineSystem() {
        saveData();
    }

    void saveData() {
        FileManager::saveFlights(flightRepo.getAll());
        FileManager::saveReservations(reservationRepo.getAll());
    }

    void displayFlightsHeader() const {
        std::cout << "-----------------------------------------------------------------------\n";
        std::cout << std::left << std::setw(10) << "Flight"
                  << std::setw(14) << "Origin"
                  << std::setw(14) << "Destination"
                  << std::setw(18) << "Date & Time"
                  << std::setw(10) << "Fare($)"
                  << std::setw(8) << "Seats" << "\n";
        std::cout << "-----------------------------------------------------------------------\n";
    }

    void viewAllFlights() const {
        displayFlightsHeader();
        for (const auto& f : flightRepo.getAll()) {
            std::cout << f << "\n";
        }
        std::cout << "-----------------------------------------------------------------------\n";
    }

    void addFlight(const Flight& f) {
        flightRepo.add(f);
        saveData();
    }

    void searchFlights(const std::string& orig, const std::string& dest, const std::string& date) const {
        displayFlightsHeader();
        bool found = false;
        for (const auto& f : flightRepo.getAll()) {
            bool origMatch = orig.empty() || f.getOrigin() == orig;
            bool destMatch = dest.empty() || f.getDestination() == dest;
            bool dateMatch = date.empty() || f.getSchedule().getDate() == date;

            if (origMatch && destMatch && dateMatch) {
                std::cout << f << "\n";
                found = true;
            }
        }
        std::cout << "-----------------------------------------------------------------------\n";
        if (!found) {
            std::cout << "No matching flights found for the specified criteria.\n";
        }
    }

    void bookTicket(const std::string& flightNum, const Passenger& passenger) {
        Flight* selectedFlight = nullptr;
        for (auto& f : flightRepo.getAll()) {
            if (f.getFlightNumber() == flightNum) {
                selectedFlight = &f;
                break;
            }
        }

        if (!selectedFlight) {
            throw ReservationException("Error: Flight " + flightNum + " does not exist.");
        }

        if (selectedFlight->getAvailableSeats() <= 0) {
            throw ReservationException("Error: Flight " + flightNum + " is fully booked.");
        }

        selectedFlight->bookSeat();
        Reservation newRes(passenger, *selectedFlight);
        reservationRepo.add(newRes);
        saveData();

        std::cout << "\nSeat successfully reserved!\n";
        std::cout << newRes.getTicket() << "\n";
    }

    void cancelTicket(const std::string& bookingId) {
        bool found = false;
        for (auto& r : reservationRepo.getAll()) {
            if (r == bookingId) {
                found = true;
                if (r.getStatus() == "CANCELLED") {
                    throw ReservationException("Notice: Booking " + bookingId + " is already cancelled.");
                }

                r.cancel();
                for (auto& f : flightRepo.getAll()) {
                    if (f.getFlightNumber() == r.getFlight().getFlightNumber()) {
                        f.cancelSeat();
                        break;
                    }
                }
                saveData();
                std::cout << "Reservation " << bookingId << " has been successfully cancelled.\n";
                return;
            }
        }

        if (!found) {
            throw ReservationException("Error: Booking ID " + bookingId + " not found.");
        }
    }

    void displayTicket(const std::string& bookingId) const {
        for (const auto& r : reservationRepo.getAll()) {
            if (r == bookingId) {
                std::cout << r.getTicket() << "\n";
                // Demonstrating Base Class pointer Dynamic Polymorphism
                std::unique_ptr<Person> personPtr = std::make_unique<Passenger>(r.getPassenger());
                std::cout << "--- Passenger Profile (Polymorphic Output) ---\n";
                personPtr->displayDetails();
                return;
            }
        }
        throw ReservationException("Error: No ticket found for Booking ID " + bookingId);
    }

    void displayReports() const {
        std::cout << "\n================ BOOKINGS REPORT ================\n";
        std::cout << std::left << std::setw(12) << "Booking ID"
                  << std::setw(18) << "Passenger"
                  << std::setw(12) << "Flight"
                  << std::setw(14) << "Status" << "\n";
        std::cout << "-------------------------------------------------\n";
        for (const auto& r : reservationRepo.getAll()) {
            std::cout << std::left << std::setw(12) << r.getBookingId()
                      << std::setw(18) << r.getPassenger().getName()
                      << std::setw(12) << r.getFlight().getFlightNumber()
                      << std::setw(14) << r.getStatus() << "\n";
        }
        std::cout << "=================================================\n";
    }
};

// -------------------------------------------------------------
// Helpers & Menus
// -------------------------------------------------------------
std::string toUpper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

void adminMenu(AirlineSystem& system) {
    int choice = 0;
    while (choice != 3) {
        std::cout << "\n--- ADMINISTRATOR MENU ---\n"
                  << "1. Add New Flight\n"
                  << "2. View All Bookings (Report)\n"
                  << "3. Return to Main Menu\n"
                  << "Select option: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string num, orig, dest, date, time;
            double fare;
            int cap;
            std::cout << "Enter Flight Number (e.g., PK-101): ";
            std::cin >> num;
            std::cout << "Enter Origin: ";
            std::cin >> orig;
            std::cout << "Enter Destination: ";
            std::cin >> dest;
            std::cout << "Enter Date (YYYY-MM-DD): ";
            std::cin >> date;
            std::cout << "Enter Departure Time (HH:MM): ";
            std::cin >> time;
            std::cout << "Enter Fare: ";
            std::cin >> fare;
            std::cout << "Enter Seat Capacity: ";
            std::cin >> cap;

            system.addFlight(Flight(toUpper(num), toUpper(orig), toUpper(dest), DateTime(date, time), fare, cap));
            std::cout << "Flight added successfully!\n";
        } else if (choice == 2) {
            system.displayReports();
        }
    }
}

void passengerMenu(AirlineSystem& system) {
    int choice = 0;
    while (choice != 5) {
        std::cout << "\n--- PASSENGER / BOOKING MENU ---\n"
                  << "1. View Available Flights\n"
                  << "2. Search Flights\n"
                  << "3. Book a Flight\n"
                  << "4. Cancel Reservation\n"
                  << "5. View Ticket\n"
                  << "6. Return to Main Menu\n"
                  << "Select option: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            system.viewAllFlights();
        } else if (choice == 2) {
            std::string orig, dest, date;
            std::cout << "Enter Origin (or - to skip): ";
            std::cin >> orig;
            std::cout << "Enter Destination (or - to skip): ";
            std::cin >> dest;
            std::cout << "Enter Travel Date [YYYY-MM-DD] (or - to skip): ";
            std::cin >> date;

            system.searchFlights(orig == "-" ? "" : toUpper(orig),
                                 dest == "-" ? "" : toUpper(dest),
                                 date == "-" ? "" : date);
        } else if (choice == 3) {
            std::string fNum, pId, pName, contact, passNo;
            std::cout << "Enter Flight Number to Book: ";
            std::cin >> fNum;
            std::cout << "Enter Passenger ID/CNIC: ";
            std::cin >> pId;
            std::cout << "Enter Passenger Full Name: ";
            std::cin.ignore();
            std::getline(std::cin, pName);
            std::cout << "Enter Contact Number: ";
            std::getline(std::cin, contact);
            std::cout << "Enter Passport Number: ";
            std::cin >> passNo;

            Passenger passenger(pId, pName, contact, passNo);
            try {
                system.bookTicket(toUpper(fNum), passenger);
            } catch (const ReservationException& ex) {
                std::cout << "\n[!] Exception Caught: " << ex.what() << "\n";
            }
        } else if (choice == 4) {
            std::string bId;
            std::cout << "Enter Booking ID to Cancel (e.g., RES1001): ";
            std::cin >> bId;
            try {
                system.cancelTicket(toUpper(bId));
            } catch (const ReservationException& ex) {
                std::cout << "\n[!] Exception Caught: " << ex.what() << "\n";
            }
        } else if (choice == 5) {
            std::string bId;
            std::cout << "Enter Booking ID to View Ticket: ";
            std::cin >> bId;
            try {
                system.displayTicket(toUpper(bId));
            } catch (const ReservationException& ex) {
                std::cout << "\n[!] Exception Caught: " << ex.what() << "\n";
            }
        } else if (choice == 6) {
            break;
        }
    }
}

// -------------------------------------------------------------
// Main Function
// -------------------------------------------------------------
int main() {
    AirlineSystem system;
    int roleChoice = 0;

    std::cout << "====================================================\n";
    std::cout << "      AIRLINE TICKET RESERVATION SYSTEM (OOP)       \n";
    std::cout << "====================================================\n";

    while (true) {
        std::cout << "\n--- MAIN ROLE SELECTOR ---\n"
                  << "1. Passenger Portal\n"
                  << "2. Administrator Portal\n"
                  << "3. Exit System\n"
                  << "Choose an option: ";
        if (!(std::cin >> roleChoice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (roleChoice == 1) {
            passengerMenu(system);
        } else if (roleChoice == 2) {
            adminMenu(system);
        } else if (roleChoice == 3) {
            std::cout << "Saving records and terminating session. Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice. Please choose 1, 2, or 3.\n";
        }
    }

    return 0;
}
