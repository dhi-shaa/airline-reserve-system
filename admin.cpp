#include <iostream>
#include <cstring>
#include <fstream>
#include <sstream>
#include "admin.h"
using namespace std;

//Function defintions of FlightList class

void FlightList::addFlight() 
{
    ofstream fout("flights.txt", ios::app);
    if (!fout)
    {
        cout << "Error opening file.\n";
        return;
    }
    cout << "Enter boarding: ";
    cin >> from;
    cout << "Enter destination: ";
    cin >> to;
    cout << "Enter Flight ID: ";
    cin >> FlightId;
    cout << "Enter Airline: ";
    cin >> airline;
    cout << "Enter Date (dd-mm-yyyy): ";
    cin >> date;
    cout << "Enter Time: ";
    cin >> time;
    cout << "Enter Gate: ";
    cin >> gate;
    cout << "Enter Category: ";
    cin >> category;
    cout << "Enter number of layovers/Stops: ";
    cin >> no_of_layovers;

    fout << from << "," << to << "," << FlightId << "," << airline << "," << date << "," << time << "," << gate << "," << category << "," << no_of_layovers << "\n";

    fout.close();
    cout << "Flight added successfully.\n";
}

void FlightList::updateFlight() 
{
    int id;
    cout << "Enter Flight ID to update: ";
    cin >> id;

    ifstream infile("flights.txt");
    ofstream tempfile("temp.txt");

    string line;
    bool found = false;
    while (getline(infile, line))
    {
        stringstream ss(line);
        string tempAirline;
        int tempId;
        ss >> tempAirline;
        ss.ignore(); // skip comma
        ss >> tempId;

        if (tempId == id)
        {
            found = true;
            cout << "Enter new airline: ";
            cin >> airline;
            cout << "Enter new date: ";
            cin >> date;
            cout << "Enter new time: ";
            cin >> time;
            cout << "Enter new gate: ";
            cin >> gate;
            cout << "Enter new category: ";
            cin >> category;
            cout << "Enter new no. of layovers: ";
            cin >> no_of_layovers;
            tempfile << airline << "," << tempId << "," << date << "," << time << "," << gate << "," << category << "," << no_of_layovers << "\n";
        }
        else
        {
            tempfile << line << "\n";
        }
    }

    infile.close();
    tempfile.close();
    remove("flights.txt");
    rename("temp.txt", "flights.txt");

    if (found)
        cout << "Flight updated successfully.\n";
    else
        cout << "Flight not found.\n";
}

void FlightList::removeFlight() 
{
    	int id;
    	cout << "Enter Flight ID to remove: ";
    	cin >> id;

    	ifstream infile("flights.txt");
    	ofstream tempfile("temp.txt");

    	string line;
    	bool found = false;
    	while (getline(infile, line)) 
	    {
        	stringstream ss(line);
        	string token;
        	getline(ss, token, ',');
        	getline(ss, token, ',');
        	int tempId = stoi(token);

        	if (tempId == id) 
		    {
            		found = true;
            		continue; // Skip this line
        	} 
		    else 
		    {
            		tempfile << line << "\n";
            }
    	}

    	infile.close();
    	tempfile.close();
    	remove("flights.txt");
    	rename("temp.txt", "flights.txt");

    	if (found) 
		cout << "Flight removed.\n";
    	else 
		cout << "Flight ID not found.\n";
}

void FlightList::viewAllFlights() 
{
    	ifstream fin("flights.txt");
    	string line;

    	cout << "\n------ All Flights ------\n";
    	while (getline(fin, line)) 
	    {
        	cout << line << endl;
    	}
    	fin.close();
}

//Function definitions of AdminInfo class

void AdminInfo::saveProfile() 
{
    	ofstream file("admins.txt", ios::app);
    	if (!file) 
	    {
        	cout << "Error opening admins.txt\n";
        	return;
    	}

    	file << adminid << "," << name << "," << emailid << "," << role << "\n";
    	file.close();
    	cout << "Admin profile saved successfully.\n";
}

void AdminInfo::inputAdmin()
{
	cout << "\nEnter the Admin Details\n";
	cout << "Enter admin id: ";
	cin >> adminid;
	cout << "Enter name: ";
	cin >> name;
	cout << "Enter email id: ";
	cin >> emailid;
	cout << "Enter role: ";
	getline(cin,role);
}

void AdminInfo::viewAllAdmins() 
{
    	ifstream file("admins.txt");
    	if (!file) 
	    {
        	cerr << "Error opening admins.txt\n";
        	return;
    	}

    	string line;
    	cout << "\n------ All Admins ------\n";
    	while (getline(file, line)) 
	    {
        	stringstream ss(line);
        	string id, n, email, r;
        	getline(ss, id, ',');
        	getline(ss, n, ',');
        	getline(ss, email, ',');
        	getline(ss, r, ',');

        	cout << "Admin ID: " << id << ", Name: " << n << ", Email: " << email << ", Role: " << r << "\n";
    	}

    file.close();
}

//Function definitions of UserManagement class

void UserManagement::verifyUser() 
{
    	cout << "User verified.\n";
}

void UserManagement::deactivateAcct() 
{
    	cout << "User account deactivated.\n";
}

void UserManagement::listAllUsers() 
{
    	ifstream file("users.txt");
    	string line;

    	cout << "\n----- All Users -----\n";
    	while (getline(file, line)) 
	    {
        	cout << line << endl;
    	}
    	file.close();
}

//Function definitions of BookingManagement class

void BookingManagement::viewAllBookings() 
{
    	ifstream file("bookings.txt");
    	string line;

    	cout << "\n------ All Bookings ------\n";
    	while (getline(file, line)) 
	    {
        	cout << line << endl;
    	}
    	file.close();
}

void BookingManagement::updateBookingStatus() 
{
    	cout << "Booking status updated.\n";
}

void BookingManagement::searchBookingById() 
{
    	int id;
    	cout << "Enter Booking ID to search: ";
    	cin >> id;

    	ifstream file("bookings.txt");
    	string line;
    	bool found = false;
    	while (getline(file, line)) 
	    {
        	stringstream ss(line);
        	string temp;
        	getline(ss, temp, ','); // assuming first field is ID
        	if (stoi(temp) == id) 
		    {
            		cout << "Booking Found: " << line << endl;
            		found = true;
            		break;
        	}
    	}
    	if (!found) 
	    {
        	cout << "Booking ID not found.\n";
    	}
    	file.close();
}

//Function definitions of PaymentManagement class

void PaymentManagement::viewAllPayments() 
{
    	ifstream file("payments.txt");
    	string line;

    	cout << "\n------ All Payments ------\n";
    	while (getline(file, line)) 
	    {
        	cout << line << endl;
    	}
    	file.close();
}

double PaymentManagement::calculateRevenue() 
{
    	ifstream file("payments.txt");
    	string line;
    	double total = 0.0;
    	while (getline(file, line)) 
	    {
        	stringstream ss(line);
        	string id, amountStr;
        	getline(ss, id, ',');
        	getline(ss, amountStr, ',');
        	total += stod(amountStr);
    	}
    	cout << "Total Revenue: $" << total << endl;
    	return total;
	file.close();
}
