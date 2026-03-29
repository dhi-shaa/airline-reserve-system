//function definition for user class

#include <iostream>
#include "user.h"
#include "admin.h"
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

SearchFlights::SearchFlights(string from, string to, string date, int cnt) 
    : Boarding(from), Destination(to), Date_of_Departure(date), PassengerCount(cnt) {}

void SearchFlights::getFlightQuery()
{
    cout << "Enter boarding: ";
    cin >> Boarding;
    cout << "Enter destination: ";
    cin >> Destination;
    cout << "Enter required date: ";
    cin >> Date_of_Departure;
    cout << "Enter no. of passengers: ";
    cin >> PassengerCount;
}

int SearchFlights::displaySearchResults() 
{
    int id;
    cout << "Search Results for: " << Boarding << " -> " << Destination 
         << " on " << Date_of_Departure << endl;
    cout << "-----------------------------------------------------------" << endl;

    bool found = false;
    for (int i = 0; i < MAX_FLIGHTS; ++i) {
        if (flights[i].from == Boarding && flights[i].to == Destination && flights[i].date == Date_of_Departure) {
            found = true;
            cout << "Flight ID: " << flights[i].FlightId << endl;
            cout << "Airline: " << flights[i].airline << endl;
            cout << "Time: " << flights[i].time << endl;
            cout << "Gate: " << flights[i].gate << endl;
            cout << "Category: " << flights[i].category << endl;
            cout << "Layovers: " << flights[i].no_of_layovers << endl;
            cout << "---------------------------------------------" << endl;
        }
    }

    if (found)
    {
        cout << "Enter preferred flight ID: ";
        cin >> id;
        return id;
    }

    if (!found) 
    {
        cout << "No flights found matching your search criteria.\n";
        return;
    }
}

void FlightBooking::getSelection(int id)
{
    srand(time(0));
    for(int i = 0; i<MAX_FLIGHTS; i++)
    {
        if(id==flights[i].FlightId)
        {
            BookingID = rand() % 1000000;
            ID_Array[1] = BookingID;
            ID_Array[2] = id;
            from = flights[i].from;
            to = flights[i].to;
            airline = flights[i].airline;
            FlightId = flights[i].FlightId;
            date =  flights[i].date;
            time = flights[i].time;
            gate = flights[i].gate;
            category = flights[i].category;
            no_of_layovers = flights[i].no_of_layovers;
        }
    }
}

PersonalInfo::PersonalInfo(string name, char sex, int age, long int phone, string email) 
    : Name(name), Gender(sex), Age(age), PhoneNo(phone), EmailID(email) {}

void PersonalInfo::getInfo()
{
    srand(time(0));
    UserID = rand()%100000;
    ID_Array[0] = UserID;
    cout << "Enter passenger name: ";
    cin >> Name;
    cout << "Enter passenger gender: ";
    cin >> Gender;
    cout << "Enter passenger age: ";
    cin >> Age;
    cout << "Enter contact number: ";
    cin >> PhoneNo;
    cout << "Enter contact email-id: ";
    cin >> EmailID;

    ofstream fout("users.txt", ios::app);
    if (fout.is_open()) 
    {
        fout << UserID << "," << Name << "," << Gender << "," << Age << "," << PhoneNo << "," << EmailID << "," << ID_Array[1] << "," << ID_Array[2];
        fout.close();
    } 
    else 
    {
        cout << "Error opening file to write user info.\n";
    }
}

void Payment::getPaymentInfo()
{
    srand(time(0));
    PaymentID = rand()%10000;
    UserID = ID_Array[0];
    BookingID = ID_Array[1];
    cout << "Enter payment method: ";
    cin >> PaymentMethod;

}

void Payment::generateReceipt() 
{
    cout << "\n--- Payment Receipt ---\n";
    cout << "Payment ID: " << PaymentID << endl;
    cout << "User ID: " << UserID << endl;
    cout << "Booking ID: " << BookingID << endl;
    cout << "Payment Method: " << PaymentMethod << endl;

    ofstream fout("users.txt", ios::app);
    if (fout.is_open()) 
    {
        fout << PaymentID << "," << PaymentMethod << "," << "\n";
        fout.close();
    } 
    else 
    {
        cout << "Error writing payment info to file.\n";
    }
}
