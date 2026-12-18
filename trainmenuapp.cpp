#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Stations {
private:
    string cities;
    string codes;
public:
    Stations(string ci, string co) {
        cities=ci;
        codes=co;
    }
    void display() {
        cout << cities << '(' << codes << ')' << endl;
    }
};

class Trains {
private:
    int trainsid;
    int capacity;
    string fromstation;
    string tostation;
public:
    int seats[20];
    Trains(int id, int cap, string f, string t) {
        trainsid=id;
        fromstation=f;
        tostation=t;
        if (cap>20) {
            capacity=20;
        } else {
            capacity=cap;
        }
        for (int i=0; i<20; i++) {
            seats[i]=0;
        }
    }
    int getid() { return trainsid; }
    int getcapacity() { return capacity; }
    string getfrom() { return fromstation; }
    string getto() { return tostation; }
    void displayseatsarray() {
        cout << capacity << " - ";
        for (int i=0; i<capacity; i++) {
            cout << "[" << seats[i] << "]";
        }
        cout << endl;
        cout << "Free seat numbers: ";
        for (int i=0; i<capacity; i++) {
            if (seats[i]==0) {
                cout << (i+1) << " ";
            }
        }
        cout << endl;
    }
    void trainsdisplay() {
        cout << "Train ID: " << trainsid
             << " | Capacity: " << capacity
             << " | " << fromstation << " -> " << tostation << endl;
    }
};

class Travellers {
public:
    string name;
    string mobile;
    Travellers(string n, string mo) {
        name=n;
        mobile=mo;
    }
};

class Reservations {
public:
    int id;
    int tid;
    string from;
    string to;
    string name;
    string mob;
    int seat;
    int amount;
    string paymethod;
    string status;
    Reservations(int a, int b, string c, string d, string e, string f, int g, int amt, string pm) {
        id=a;
        tid=b;
        from=c;
        to=d;
        name=e;
        mob=f;
        seat=g;
        amount=amt;
        paymethod=pm;
        status="CONFIRMED";
    }
    void display() {
        cout << "\nBooking #" << id
             << " | Status: " << status
             << " | Train ID: " << tid
             << " | Route: " << from << " -> " << to << endl;
        cout << "  Passenger: " << name
             << " | Mobile: " << mob
             << " | Seat: " << seat
             << " | Paid if card / else collect cash: " << amount << " -" << paymethod << endl;
    }
};

int main() {
    vector<Stations> station;
    station.push_back(Stations("Tbilisi", "TBS"));
    station.push_back(Stations("Borjomi", "BOR"));
    station.push_back(Stations("Bakuriani", "BAK"));
    vector<Trains> train;
    train.push_back(Trains(245, 20, "TBS", "BAK"));
    train.push_back(Trains(246, 20, "TBS", "BAK"));
    train.push_back(Trains(324, 15, "BOR", "BAK"));
    train.push_back(Trains(325, 18, "BOR", "BAK"));
    train.push_back(Trains(456, 12, "TBS", "BOR"));
    train.push_back(Trains(457, 16, "TBS", "BOR"));
    vector<Reservations> reservations;
    int nextbookingid=1;
    int ticketprice=25;
    int choice=-1;
    while (choice!=0) {
        cout << "\nTRAIN TICKET RESERVATION MENU" << endl;
        cout << "1. Show Stations" << endl;
        cout << "2. Book Ticket" << endl;
        cout << "3. View Reservations" << endl;
        cout << "4. Cancel Reservations" << endl;
        cout << "0. Exit Page" << endl;
        cout << "Enter choice (Eg: 1,2,3): ";
        cin >> choice;
        switch (choice) {
            case 1: {
                cout << "\nStations that Our Trains travel:" << endl;
                for (int i=0; i<(int)station.size(); i++) {
                    station[i].display();
                }
                break;
            }
            case 2: {
                string fromcode, tocode;
                cout << "\n--- BOOK TICKET ---" << endl;
                cout << "Enter From station code (e.g TBS): ";
                cin >> fromcode;
                cout << "Enter To station code (e.g BAK): ";
                cin >> tocode;
                cout << "\nMatching Trains:" << endl;
                int matches=0;
                for (int i=0; i<(int)train.size(); i++) {
                    if (train[i].getfrom()==fromcode && train[i].getto()==tocode) {
                        train[i].trainsdisplay();
                        matches++;
                    }
                }
                if (matches==0) {
                    cout << "No trains found for this route" << endl;
                    break;
                }
                int chosentrainid;
                cout << "\nEnter Train ID: ";
                cin >> chosentrainid;
                int trindex=-1;
                for (int i=0; i<(int)train.size(); i++) {
                    if (train[i].getid()==chosentrainid &&
                        train[i].getfrom()==fromcode &&
                        train[i].getto()==tocode) {
                        trindex=i;
                    }
                }
                if (trindex==-1) {
                    cout << "Invalid Train ID for the selected route" << endl;
                    break;
                }
                int cap=train[trindex].getcapacity();
                int count;
                cout << "Enter number of passengers (max " << cap << "): ";
                cin >> count;
                if (count<=0 || count>cap) {
                    cout << "Enter a number between 1 and " << cap << endl;
                    break;
                }
                string names[20];
                string mobiles[20];
                int bookedseats[20];
                for (int i=0; i<count; i++) {
                    cout << "\nPassenger " << (i+1) << endl;
                    cout << "Enter name: ";
                    cin >> names[i];
                    cout << "Enter mobile number: ";
                    cin >> mobiles[i];
                }
                cout << "\nSeat Map (0 = Free, 1 = Taken):\n";
                train[trindex].displayseatsarray();
                for (int i=0; i<count; i++) {
                    int seatnum=0;
                    cout << "Enter seat number for " << names[i] << ": ";
                    cin >> seatnum;
                    while (seatnum<1 || seatnum>cap || train[trindex].seats[seatnum-1]==1) {
                        cout << "Seat " << seatnum << " is invalid or already taken Enter Available Seat Number: ";
                        cin >> seatnum;
                    }
                    train[trindex].seats[seatnum-1]=1;
                    bookedseats[i]=seatnum;
                }
                int totalamount=count*ticketprice;
                string paymethod;
                cout << "\nTotal amount: " << totalamount << endl;
                cout << "Payment method (card/cash): ";
                cin >> paymethod;
                if (paymethod=="card") {
                    string number;
                    cout << "Enter card number: ";
                    cin >> number;
                } else if (paymethod=="cash") {
                    cout << "Pay " << totalamount << " at ticket counter" << endl;
                }
                string confirm;
                cout << "Pay and confirm ticket? (yes/no): ";
                cin >> confirm;
                if (confirm=="yes" || confirm=="YES" || confirm=="y" || confirm=="Y") {
                    cout << "\n=== TICKETS CONFIRMED ===" << endl;
                    for (int i=0; i<count; i++) {
                        Reservations rec(
                            nextbookingid, chosentrainid, fromcode, tocode,
                            names[i], mobiles[i], bookedseats[i],
                            totalamount, paymethod
                        );
                        reservations.push_back(rec);
                        rec.display();
                        nextbookingid++;
                    }
                } else {
                    for (int i=0; i<count; i++) {
                        train[trindex].seats[bookedseats[i]-1]=0;
                    }
                    cout << "Payment/booking cancelled Seats reset to 0" << endl;
                }
                break;
            }
            case 3: {
                cout << "\n--- VIEW RESERVATIONS ---" << endl;
                if (reservations.size()==0) {
                    cout << "No reservations found" << endl;
                }
                for (int i=0; i<(int)reservations.size(); i++) {
                    reservations[i].display();
                }
                break;
            }
            case 4: {
                int id;
                cout << "\n--- CANCEL RESERVATION ---" << endl;
                cout << "Enter Booking ID to cancel: ";
                cin >> id;
                int found=0;
                for (int i=0; i<(int)reservations.size(); i++) {
                    if (reservations[i].id!=id) {
                        continue;
                    }
                    found=1;
                    if (reservations[i].status=="CANCELED") {
                        cout << "Booking #" << id << " is already canceled" << endl;
                        break;
                    }
                    reservations[i].status="CANCELED";
                    for (int t=0; t<(int)train.size(); t++) {
                        if (train[t].getid()==reservations[i].tid) {
                            train[t].seats[reservations[i].seat-1]=0;
                            break;
                        }
                    }
                    cout << "Booking #" << id << " canceled, and has refunded "
                         << reservations[i].amount << ", or collect in counter, and seat number "
                         << reservations[i].seat << " set to 0" << endl;
                    break;
                }
                if (found==0) {
                    cout << "Booking ID not found" << endl;
                }
                break;
            }
            case 0: {
                cout << "Exiting Page" << endl;
                break;
            }
        }
    }
    return 0;
}