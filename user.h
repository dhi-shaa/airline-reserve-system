//class declaration for user functions

#ifndef USER_H_INCLUDED
#define USER_H_INCLUDED

#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include "admin.h"
using namespace std;

int ID_Array[3];

class SearchFlights                 //stores details of all available flights in the airline
{
    public:
        string Boarding;
        string Destination;
        string Date_of_Departure;
        int PassengerCount;

        static const int MAX_FLIGHTS = 20;
        FlightList flights[MAX_FLIGHTS];  // Composition: holds a list of flights
  
        SearchFlights(string from, string to, string date, int cnt) {}
        void getFlightQuery();       //gets required flight details from user
        int displaySearchResults();
};

class FlightBooking : public FlightList   //inherits admin class object: specifies flight chosen by user
{
    public:
        static const int MAX_FLIGHTS = 20;
        FlightList flights[MAX_FLIGHTS];

        int BookingID;
        void getSelection(int id) {}
};

class PersonalInfo     //flight information + personal information
{
    public:
        int UserID;
        string Name;
        char Gender;
        int Age;
        long int PhoneNo;
        string EmailID;

        PersonalInfo(string name, char sex, int age, long int phone, string email) {}
        void getInfo() {}
};

class Payment
{
public:
    int PaymentID;
    int UserID;
    int BookingID;
    string PaymentMethod;
    string PaymentStatus;

    void getPaymentInfo();
    void generateReceipt();
};

#endif