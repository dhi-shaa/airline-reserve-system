#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "admin.h"
#include "user.h"
using namespace std;

class LoginManager 
{
public:
    string username;
    string password;
    string role;

    bool authenticateUser() 
    {
        cout << "Enter User ID: ";
        cin >> username;
        cout << "Enter Password: ";
        cin >> password;
        ifstream userFile("user_credentials.txt");
        string id, pass;
        while (userFile >> id >> pass) 
        {
            if (id == username && pass == password) 
                return true;
        }
        return false;
    }

    bool authenticateAdmin() 
    {
        cout << "Enter Admin ID: ";
        cin >> username;
        cout << "Enter Password: ";
        cin >> password;
        ifstream adminFile("admin_credentials.txt");
        string id, pass;
        while (adminFile >> id >> pass) 
        {
            if (id == username && pass == password) 
                return true;
        }
        return false;
    }

    void userSignUp()
    {
        cout << "Choose a User ID: ";
        cin >> username;
        cout << "Choose a Password: ";
        cin >> password;
        ofstream out("user_credentials.txt", ios::app);
        out << username << " " << password << "\n";
        out.close();
        cout << "User signed up successfully.\n";
    }
};

// Function Prototypes
void adminMenu();
void userMenu();

int main() 
{
    LoginManager login;
    int choice;

    do {
        cout << "\n--- Airline Reservation System ---\n";
        cout << "1. Admin Login\n";
        cout << "2. User Login\n";
        cout << "3. User Sign Up\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) 
        {
            case 1:
                if (login.authenticateAdmin()) 
                {
                    cout << "Admin Login Successful.\n";
                    adminMenu();
                } 
                else 
                {
                    cout << "Invalid Admin Credentials.\n";
                }
                break;
            case 2:
                if (login.authenticateUser()) 
                {
                    cout << "User Login Successful.\n";
                    userMenu();
                } 
                else 
                {
                    cout << "Invalid User Credentials.\n";
                }
                break;
            case 3:
                login.userSignUp();
                break;
            case 4:
                cout << "Exiting the system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}

void adminMenu() 
{
    FlightList flightList;
    AdminInfo admin;
    BookingManagement booking;
    PaymentManagement payment;
    UserManagement users;

    int choice;
    do {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Flight\n";
        cout << "2. Update Flight\n";
        cout << "3. Remove Flight\n";
        cout << "4. View All Flights\n";
        cout << "5. View All Users\n";
        cout << "6. View All Bookings\n";
        cout << "7. View All Payments\n";
        cout << "8. Calculate Revenue\n";
        cout << "9. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) 
        {
            case 1:
                flightList.addFlight();
                break;
            case 2:
                flightList.updateFlight();
                break;
            case 3:
                flightList.removeFlight();
                break;
            case 4:
                flightList.viewAllFlights();
                break;
            case 5:
                users.listAllUsers();
                break;
            case 6:
                booking.viewAllBookings();
                break;
            case 7:
                payment.viewAllPayments();
                break;
            case 8:
                payment.calculateRevenue();
                break;
            case 9:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 9);
}

void userMenu() 
{
    SearchFlights search("", "", "", 0);
    FlightBooking booking;
    PersonalInfo* user = nullptr;
    Payment payment;

    int choice;
    do {
        cout << "\n--- User Menu ---\n";
        cout << "1. Search Flights\n";
        cout << "2. Book Flight\n";
        cout << "3. Enter Personal Info\n";
        cout << "4. Make Payment\n";
        cout << "5. Generate Receipt\n";
        cout << "6. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) 
        {
            case 1:
                search.getFlightQuery();
                search.displaySearchResults();
                break;
            case 2:
            {
                int id;
                cout << "Enter Flight ID to book: ";
                cin >> id;
                booking.getSelection(id);
                break;
            }
            case 3:
            {
                string name, email;
                char gender;
                int age;
                long int phone;
                cout << "Enter name: ";
                cin >> name;
                cout << "Enter gender (M/F): ";
                cin >> gender;
                cout << "Enter age: ";
                cin >> age;
                cout << "Enter phone number: ";
                cin >> phone;
                cout << "Enter email: ";
                cin >> email;
                user = new PersonalInfo(name, gender, age, phone, email);
                user->getInfo();
                break;
            }
            case 4:
                payment.getPaymentInfo();
                break;
            case 5:
                payment.generateReceipt();
                break;
            case 6:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 6);

    delete user;
}