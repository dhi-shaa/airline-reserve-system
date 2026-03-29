#ifndef ADMIN_H_INCLUDED
#define ADMIN_H_INCLUDED

#include <iostream>
#include <cstring>
using namespace std;

class FlightList
{
     	public:
        	string from;
            string to;
            string airline;
        	int FlightId;
		    string date;
        	string time;
        	int gate;   
        	string category;
        	int no_of_layovers;

            FlightList () {}
		    void addFlight();
            void updateFlight();
            void removeFlight();
            void viewAllFlights();
};

class AdminInfo
{
	public:
		int adminid;
		string name;
		string emailid;
		string role;

		AdminInfo() {}
		void inputAdmin();
		void saveProfile();     // Save current admin to file
		void viewAllAdmins();
		void displayProfile();
};

class UserManagement
{
	public:
		void verifyUser();
		void deactivateAcct();
		void listAllUsers();
};

class BookingManagement : public FlightList, public UserManagement
{
	public:
		void viewAllBookings();
		void updateBookingStatus();
		void searchBookingById();
};

class PaymentManagement
{
	public:
		void viewAllPayments();
		double calculateRevenue();
};


#endif