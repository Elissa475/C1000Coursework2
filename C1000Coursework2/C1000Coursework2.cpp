#include <iostream>
#include <string>
using namespace std;

class booking
{
private:
	string startTime, endTime, bookingID, roomNumber;

public:
	booking() // Defualt and custom constructor for booking class
	{
		startTime = "";
		endTime = "";
		roomNumber = "";
		bookingID = "";
	}

	booking(string sD, string eD, string sT, string eT, string ID, string rN)
	{
		startTime = sT;
		endTime = eT;
		bookingID = ID;
		roomNumber = rN;
	}

	void getBookingTime(string& sT, string& eT)
	{
		sT = startTime;
		eT = endTime;
	}

	string getRoomNumber()
	{
		return roomNumber;
	}

	string getBookingID()
	{
		return bookingID;
	}
};

void displayMenu() // displays main menu to the user
{
	cout << "Enter a number to select an option:" << endl;
	cout << "1. Create a booking" << endl;
	cout << "2. Delete a booking" << endl;
	cout << "3. View a booking" << endl;
	cout << ": ";
}

string spacesRemoval(string s) // function to remove spaces from a string for date formatting
{
	for (int i = 0; i < s.length(); i++)
	{
		if (s[i] == ' ')
		{
			s.erase(i, 1);
		}
	}

	cout << s << endl;
	return s;
}

void createBooking(booking bookings[], string rooms[]) // function to create a booking
{
	string firstName, lastName, startTime, endTime, bookingID;
	bool booked;

	cout << "Enter client first name: "; // Enter information for the booking
	cin >> firstName;
	cout << "Enter client last name: ";
	cin >> lastName;
	cout << "Enter start date and time (dd/mm/yyyy,hh:mm) (24hr): ";
	cin >> startTime;
	cout << "Enter end date and time (dd/mm/yyyy,hh:mm) (24hr): ";
	cin >> endTime;

	for (int roomCounter = 0; roomCounter < 5; roomCounter++)
	{
		booked = false; // reset booked check at the start of each room

		for (int bookingCounter = 0; bookingCounter < 3; bookingCounter++)
		{
			if (rooms[roomCounter] == bookings[bookingCounter].getRoomNumber())
			{
				string bookingStartTime, bookingEndTime;
				bookings[bookingCounter].getBookingTime(bookingStartTime, bookingEndTime); // get the start and end time of the selected booking

				if ((startDate >= bookingStartDate && startDate <= bookingEndDate) || (endDate >= bookingStartDate && endDate <= bookingEndDate)) // check if the new booking overlaps with an existing booking
				{
					if ((startTime >= bookingStartTime && startTime <= bookingEndTime) || (endTime >= bookingStartTime && endTime <= bookingEndTime))
					{
						booked = true; // set booked to true if the new booking overlaps with an existing booking
						break; // break out of the loop if the room is already booked
					}
				}
			}
		}
	}
}

int main()
{
	spacesRemoval("01/02/2026, 12:00"); // test the removeSpaces function
	booking bookings[3]; // arays to store the bookings and rooms stored in the save file
	string rooms[5];

	for (int i = 0; i < 5; i++) // loop to create rooms with default values for testing, to be edited to pull bookings and rooms from save file in future
	{
		rooms[i] = i + 1;
	}

	// Test bookings:
	bookings[0] = booking("01/02/2026", "08/02/2026", "12:00", "12:00", "eeva10102", "1"); // Client name: Elissa Evans
	bookings[1] = booking("01/02/2026", "08/02/2026", "12:00", "12:00", "teva30102", "3"); // Client name: Troy Evans
	bookings[2] = booking("05/08/2026", "06/08/2026", "12:00", "09:00", "jhar20102", "4"); // Client name: John Harris

	while (true) // loop to keep the application running until the user exits
	{
		displayMenu();  // display the main menu to the user when the application is run
		int option;
		cin >> option; // get the user input for the menu option

		switch (option)
		{
		case 1: // create a booking
			createBooking(bookings, rooms);
			break;
		case 2: // delete a booking
			cout << "Delete a booking" << endl;
			break;
		case 3: // view a booking
			cout << "View a booking" << endl;
			break;
		default: // invalid input
			cout << "Invalid option, please try again." << endl;
			break;
		}
	}
}