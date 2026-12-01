#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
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

	booking(string sT, string eT, string ID, string rN)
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
	cout << "4. Exit" << endl;
	cout << ": ";
}

string dateTimeFormat(string s) // function to remove spaces from a string for date formatting
{
	for (int i = 0; i < s.length(); i++)
	{
		if (s[i] == ' ')
		{
			s[i] = '|';
		}
	}

	cout << s << endl;
	return s;
}

void createBooking(vector<booking> bookings, vector<string> rooms) // function to create a booking
{
	string firstName, lastName, startTime, endTime, bookingID;
	bool booked;

	cout << "Enter client first name: "; // Enter information for the booking
	cin >> firstName;
	cout << "Enter client last name: ";
	cin >> lastName;
	cin.ignore(1000, '\n');
	cout << "Enter start date and time (dd/mm/yyyy hh:mm) (24hr): ";
	getline(cin, startTime);
	cout << "Enter end date and time (dd/mm/yyyy hh:mm) (24hr): ";
	getline(cin, endTime);
	dateTimeFormat(startTime); // format the start and end times to replace space with comma
	dateTimeFormat(endTime);

	for (int roomCounter = 0; roomCounter < 5; roomCounter++)
	{
		booked = false; // reset booked check at the start of each room

		for (int bookingCounter = 0; bookingCounter < 3; bookingCounter++)
		{
			if (rooms[roomCounter] == bookings[bookingCounter].getRoomNumber())
			{
				string bookingStartTime, bookingEndTime;
				bookings[bookingCounter].getBookingTime(bookingStartTime, bookingEndTime); // get the start and end times of the selected booking
				if ((stoi(startTime.substr(6, 4)) >= stoi(bookingStartTime.substr(6, 4)) && stoi(startTime.substr(6, 4)) <= stoi(bookingEndTime.substr(6, 4))) || (stoi(endTime.substr(6, 4)) >= stoi(bookingStartTime.substr(6, 4)) && stoi(endTime.substr(6, 4)) <= stoi(bookingEndTime.substr(6, 4))))
				{
					if ((stoi(startTime.substr(3, 2)) >= stoi(bookingStartTime.substr(3, 2)) && stoi(startTime.substr(3, 2)) <= stoi(bookingEndTime.substr(3, 2))) || (stoi(endTime.substr(3, 2)) >= stoi(bookingStartTime.substr(3, 2)) && stoi(endTime.substr(3, 2)) <= stoi(bookingEndTime.substr(3, 2))))
					{
						if ((stoi(startTime.substr(0, 2)) >= stoi(bookingStartTime.substr(0, 2)) && stoi(startTime.substr(0, 2)) <= stoi(bookingEndTime.substr(0, 2))) || (stoi(endTime.substr(0, 2)) >= stoi(bookingStartTime.substr(0, 2)) && stoi(endTime.substr(0, 2)) <= stoi(bookingEndTime.substr(0, 2))))
						{
							if ((stoi(startTime.substr(3, 2)) >= stoi(bookingStartTime.substr(3, 2)) && stoi(startTime.substr(3, 2)) <= stoi(bookingEndTime.substr(3, 2))) || (stoi(endTime.substr(3, 2)) >= stoi(bookingStartTime.substr(3, 2)) && stoi(endTime.substr(3, 2)) <= stoi(bookingEndTime.substr(3, 2))))
							{
								if ((stoi(startTime.substr(11, 2)) >= stoi(bookingStartTime.substr(11, 2)) && stoi(startTime.substr(11, 2)) <= stoi(bookingEndTime.substr(11, 2))) || (stoi(endTime.substr(11, 2)) >= stoi(bookingStartTime.substr(11, 2)) && stoi(endTime.substr(11, 2)) <= stoi(bookingEndTime.substr(11, 2))))
								{
									if ((stoi(startTime.substr(3, 2)) >= stoi(bookingStartTime.substr(3, 2)) && stoi(startTime.substr(3, 2)) <= stoi(bookingEndTime.substr(3, 2))) || (stoi(endTime.substr(3, 2)) >= stoi(bookingStartTime.substr(3, 2)) && stoi(endTime.substr(3, 2)) <= stoi(bookingEndTime.substr(3, 2))))
									{
										if ((stoi(startTime.substr(14, 2)) >= stoi(bookingStartTime.substr(14, 2)) && stoi(startTime.substr(14, 2)) <= stoi(bookingEndTime.substr(14, 2))) || (stoi(endTime.substr(14, 2)) >= stoi(bookingStartTime.substr(14, 2)) && stoi(endTime.substr(14, 2)) <= stoi(bookingEndTime.substr(14, 2))))
										{
											booked = true; // Room is booked already, so move onto the next room
											break;
										}
									}
								}
							}
						}
					}
				}
			}
		}

		if (!booked)
		{

		}
	}
}

int main()
{
	if (!filesystem::exists("rooms.txt") || filesystem::is_empty("rooms.txt")) // if the file containing the room names doesn't exist, create the file and ask the user to input the number of rooms to create
	{
		string roomName;
		int numOfRooms;
		ofstream creatingRooms("rooms.txt");
		cout << "no rooms found, please enter the number of rooms to create: ";
		cin >> numOfRooms;  
		cin.ignore(1000, '\n');

		for (int i = 0; i < numOfRooms; i++)
		{
			getline(cin, roomName);
			creatingRooms << roomName << endl;
		}
		creatingRooms.close();
	}
	if (!filesystem::exists("bookings.csv")) // if the file containing the bookings doesn't exist, create the file
	{
		ofstream creatingBookings("bookings.csv");
		creatingBookings.close();
	}

	vector<string> rooms; // create an array of rooms with the size of the number of rooms in the file
	vector<booking> bookings;
	string line, lineSplitter, startTime, endTime, bookingID, roomNumber;
	ifstream roomsFile("rooms.txt");
	while (getline(roomsFile, line))
	{
		rooms.push_back(line);
	}
	roomsFile.close();

	ifstream bookingsFile("bookings.csv"); // take the bookings from the save file and store them in the bookings vector for in application use
	getline(bookingsFile, line); // skip the first line to ignore the column names
	while (getline(bookingsFile, line))
	{
		istringstream lineStream(line); // split the line containing the booking into individual parts to create the object
		getline(lineStream, startTime, ',');
		getline(lineStream, endTime, ',');
		getline(lineStream, bookingID, ',');
		getline(lineStream, roomNumber, ',');
		bookings.push_back(booking(startTime, endTime, bookingID, roomNumber));
	}
	bookingsFile.close();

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
		case 4: // exit the application
			cout << "Exiting the application." << endl;
			break;
		default: // invalid input
			cout << "Invalid option, please try again." << endl;
			break;
		}
	}
}