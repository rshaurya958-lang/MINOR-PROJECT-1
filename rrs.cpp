#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

/* ================= CUSTOMER LOGIN ================= */

class Customer {

private:
    string correctUsername = "admin";
    string correctPassword = "1234";

public:

    bool login() {

        string username, password;
        int attempts = 3;

        while(attempts > 0) {

            cout << "\nEnter Username: ";
            cin >> username;

            cout << "Enter Password: ";
            cin >> password;

            if(username == correctUsername && password == correctPassword) {
                cout << "\nLogin Successful!\n";
                return true;
            }

            attempts--;

            if(attempts > 0)
                cout << "Incorrect credentials. Attempts left: " << attempts << endl;
        }

        cout << "\nToo many failed attempts. Access Denied.\n";
        return false;
    }
};

/* ================= TRAIN CLASS ================= */

class Train {

private:

    string date;
    string trainName;
    int trainNumber;
    double baseFare;
    string source;
    string destination;
    int availableSeats;

public:

    void selectTrain() {

        cout << "\nEnter Source Station: ";
        getline(cin >> ws, source);

        cout << "Enter Destination Station: ";
        getline(cin >> ws, destination);

        cout << "Enter date of Joureny: ";
        cin >> date;

        cout << "\nAvailable Trains:\n";
        cout << "1. Vande Bharat (12001) - 800 Rs\n";
        cout << "2. Rajdhani Express (12301) - 1000 Rs\n";
        cout << "3. Shatabdi Express (12010) - 700 Rs\n";

        int choice;
        cin >> choice;

        switch(choice) {

            case 1:
                trainName = "Vande Bharat";
                trainNumber = 12001;
                baseFare = 800;
                availableSeats = 120;
                break;

            case 2:
                trainName = "Rajdhani Express";
                trainNumber = 12301;
                baseFare = 1000;
                availableSeats = 150;
                break;

            case 3:
                trainName = "Shatabdi Express";
                trainNumber = 12010;
                baseFare = 700;
                availableSeats = 100;
                break;

            default:
                trainName = "Vande Bharat";
                trainNumber = 12001;
                baseFare = 800;
                availableSeats = 120;
        }

        cout << "Available Seats: " << availableSeats << endl;
    }

    bool checkSeats(int passengers) {
        return passengers <= availableSeats;
    }

    void bookSeats(int passengers) {
        availableSeats -= passengers;
    }

    void cancelSeats(int passengers) {
        availableSeats += passengers;
    }

    int getSeats() const {
        return availableSeats;
    }

    double getBaseFare() const {
        return baseFare;
    }

    string getTrainDetails() const {
        return trainName + " (" + to_string(trainNumber) + ")";
    }

    string getTrainName() const {
        return trainName;
    }

    string getSource() const {
        return source;
    }

    string getDestination() const {
        return destination;
    }

    string getDate() const{
        return date;
    }
};

/* ================= QUOTA CLASS ================= */

class Quota {

private:
    string quotaType;
    double extraCharge;

public:

    void selectQuota(string trainName) {

        cout << "\nAvailable Quotas:\n";

        if(trainName == "Vande Bharat") {

            cout << "1. General\n";
            cout << "2. Premium Tatkal (+400)\n";

            int choice;
            cin >> choice;

            if(choice == 2) {
                quotaType = "Premium Tatkal";
                extraCharge = 400;
            }
            else {
                quotaType = "General";
                extraCharge = 0;
            }
        }

        else {

            cout << "1. General\n";
            cout << "2. Tatkal (+200)\n";

            int choice;
            cin >> choice;

            if(choice == 2) {
                quotaType = "Tatkal";
                extraCharge = 200;
            }
            else {
                quotaType = "General";
                extraCharge = 0;
            }
        }
    }

    double getExtraCharge() const {
        return extraCharge;
    }

    string getQuotaType() const {
        return quotaType;
    }
};

/* ================= COACH CLASS ================= */

class Coach {

private:
    string coachType;

public:

    void selectCoach(string trainName) {

        cout << "\nSelect Coach Type:\n";

        if(trainName == "Vande Bharat") {

            cout << "1. AC Chair Car\n";
            cout << "2. Executive Chair Car\n";

            int choice;
            cin >> choice;

            if(choice == 2)
                coachType = "Executive Chair Car";
            else
                coachType = "AC Chair Car";
        }

        else {

            cout << "1. AC\n";
            cout << "2. Sleeper\n";

            int choice;
            cin >> choice;

            if(choice == 1)
                coachType = "AC";
            else
                coachType = "Sleeper";
        }
    }

    string getCoachType() const {
        return coachType;
    }
};

/* ================= PASSENGER STRUCT ================= */

struct Passenger {

    string name;
    int age;
    string gender;
    string seatNumber;
};

/* ================= BOOKING CLASS ================= */

class Booking {

private:

    vector<Passenger> passengers;
    double totalFare = 0;
    bool booked = false;

    string generateSeat(string coachType) {

        int seat = rand() % 60 + 1;
        int coach = rand() % 5 + 1;

        if(coachType == "Sleeper")
            return "S" + to_string(coach) + "-" + to_string(seat);

        else if(coachType == "AC")
            return "A" + to_string(coach) + "-" + to_string(seat);

        else
            return "C" + to_string(coach) + "-" + to_string(seat);
    }

public:

    void enterPassengerDetails(string coachType) {

        int count;

        cout << "\nEnter Number of Passengers: ";
        cin >> count;

        for(int i = 0; i < count; i++) {

            Passenger p;

            cout << "\nPassenger " << i + 1 << " Name: ";
            getline(cin >> ws, p.name);

            cout << "Age: ";
            cin >> p.age;

            cout << "Gender (M/F): ";
            cin >> p.gender;

            p.seatNumber = generateSeat(coachType);

            passengers.push_back(p);
        }
    }

    bool confirmBooking(Train &train) {

        if(train.checkSeats(passengers.size())) {

            train.bookSeats(passengers.size());
            booked = true;
            return true;
        }

        cout << "Seats not available!\n";
        return false;
    }

    void calculateFare(double baseFare, double extraCharge) {

        totalFare = 0;

        for(auto &p : passengers) {

            double fare = baseFare + extraCharge;

            if(p.age >= 60) {

                double discount = fare * 0.4;
                fare -= discount;

                cout << "\nSenior Citizen Discount Applied for "
                     << p.name << endl;
            }

            totalFare += fare;
        }
    }

    void cancelBooking(Train &train) {

        if(booked) {

            train.cancelSeats(passengers.size());

            double refund = totalFare * 0.9;

            cout << "\nTicket Cancelled.\n";
            cout << "Refund Amount (10% deduction): Rs "
                 << refund << endl;

            booked = false;
        }

        else
            cout << "No booking found.\n";
    }

    double getTotalFare() const {
        return totalFare;
    }

    int getPassengers() const {
        return passengers.size();
    }

    void displayPassengers() {

        cout << "\nPassenger Details:\n";

        for(int i = 0; i < passengers.size(); i++) {

            cout << passengers[i].name
                 << " | Age: " << passengers[i].age
                 << " | Gender: " << passengers[i].gender
                 << " | Seat: " << passengers[i].seatNumber
                 << endl;
        }
    }
};

/* ================= PAYMENT (ABSTRACTION) ================= */

class Payment {
public:
    virtual void pay(double amount) = 0;
};

/* ================= PAYMENT METHODS ================= */

class UPI : public Payment {
public:
    void pay(double amount) override {
        cout << "\nPayment of Rs " << amount << " done via UPI.\n";
    }
};

class Card : public Payment {
public:
    void pay(double amount) override {
        cout << "\nPayment of Rs " << amount << " done via Card.\n";
    }
};

class NetBanking : public Payment {
public:
    void pay(double amount) override {
        cout << "\nPayment of Rs " << amount << " done via Net Banking.\n";
    }
};

/* ================= MAIN ================= */

int main() {

    srand(time(0));

    Customer c;

    if(!c.login())
        return 0;

    cout << "\n===== Railway Ticket Booking System =====\n";

    Train train;
    Quota quota;
    Coach coach;
    Booking booking;

    train.selectTrain();

    quota.selectQuota(train.getTrainName());

    coach.selectCoach(train.getTrainName());

    booking.enterPassengerDetails(coach.getCoachType());

    if(!booking.confirmBooking(train))
        return 0;

    booking.calculateFare(train.getBaseFare(), quota.getExtraCharge());

    cout << "\nTotal Fare: Rs " << booking.getTotalFare() << endl;

    cout << "\nSelect Payment Method:\n";
    cout << "1. UPI\n2. Card\n3. Net Banking\n";

    int choice;
    cin >> choice;

    Payment* payment = nullptr;

    if(choice == 1)
        payment = new UPI();

    else if(choice == 2)
        payment = new Card();

    else
        payment = new NetBanking();

    payment->pay(booking.getTotalFare());

    cout << "\n===== Booking Summary =====\n";

    booking.displayPassengers();

    cout << "Train: " << train.getTrainDetails() << endl;
    cout << "Date: " << train.getDate() << endl;
    cout << "Source: " << train.getSource() << endl;
    cout << "Destination: " << train.getDestination() << endl;
    cout << "Quota: " << quota.getQuotaType() << endl;
    cout << "Coach Type: " << coach.getCoachType() << endl;
    cout << "Passengers: " << booking.getPassengers() << endl;
    cout << "    " << endl;
    cout << "Total Paid: Rs " << booking.getTotalFare() << endl;
    cout << "Remaining Seats: " << train.getSeats() << endl;

    delete payment;

    cout << "\n1. Cancel Ticket\n2. Exit\n";

    int cancelChoice;
    cin >> cancelChoice;

    if(cancelChoice == 1)
        booking.cancelBooking(train);

    cout << "\nThank you for using Railway Reservation System.\n";

    return 0;
}