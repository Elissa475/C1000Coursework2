#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include <ctime>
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

time_t convertToTime(string bookingDate) // function to convert a string to a time_t object for date comparison
{
	tm time;

	time.tm_mday = stoi(bookingDate.substr(0, 2));
	time.tm_mon = stoi(bookingDate.substr(3, 2)) - 1;
	time.tm_year = stoi(bookingDate.substr(6, 4)) - 1900;
	time.tm_hour = stoi(bookingDate.substr(11, 2));
	time.tm_min = stoi(bookingDate.substr(14, 2));
	time.tm_sec = 0;
	return mktime(&time);
}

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
	
	if (stoi(startTime.substr(11, 2)) % 2 != 0)
	{
		if (stoi(startTime.substr(14, 2)) < 30)
		{
			int timeCorrection = stoi(startTime.substr(11, 2)) - 1;
			startTime.replace(11, 2, to_string(timeCorrection));
			cout << "Start time has been corrected to: " << startTime << endl;
		}
	}

	dateTimeFormat(startTime); // format the start and end times to replace space with comma
	dateTimeFormat(endTime);
	time_t start = convertToTime(startTime); // convert the start and end times to time format
	time_t end = convertToTime(endTime);

	for (int roomCounter = 0; roomCounter < rooms.size(); roomCounter++) // loop through rooms and bookings to find a free room
	{
		booked = false; // reset booked check at the start of each room

		for (int bookingCounter = 0; bookingCounter < bookings.size(); bookingCounter++)
		{
			if (rooms[roomCounter] == bookings[bookingCounter].getRoomNumber()) // check that the booking is for the curretly selected room
			{
				string bookingStartTime, bookingEndTime;
				bookings[bookingCounter].getBookingTime(bookingStartTime, bookingEndTime); // get the start and end times of the selected booking and convert them to time format
				time_t bookingStart = convertToTime(bookingStartTime);
				time_t bookingEnd = convertToTime(bookingEndTime);

				if ((start > bookingStart && start < bookingEnd) || (end > bookingStart && end < bookingEnd))
				{
					booked = true;
					break;
				}
				else if ((bookingStart > start && bookingStart < end) || (bookingEnd > start && bookingEnd < end))
				{
					booked = true;
					break;
				}
			}
		}

		if (!booked)
		{
			cout << "Room: " << rooms[roomCounter] << " is available." << endl;
		}
	}
	if (booked)
	{
		cout << "No rooms available for the selected time." << endl;
	}
}

int main()
{
	system("cls"); // clear console at the start of the application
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

	while (true)
	{
		cout << "Enter start date and time (dd/mm/yyyy hh:mm) (24hr): ";
		getline(cin, startTime);

		if (stoi(startTime.substr(11, 2)) % 2 != 0) // Check if the selected time fits into 2 hour time slots
		{
			if (stoi(startTime.substr(14, 2)) < 30) // Checks if the hour should be rounded up our down
			{
				int timeCorrection = stoi(startTime.substr(11, 2)) - 1; // subtract 1 from the hour if rounding down
				if (timeCorrection < 10) //  if the hour is less than 10, an extra 0 needs to be added so the format is correct
				{
					startTime.replace(11, 5, "0" + to_string(timeCorrection) + ":00"); // replace the hour and minute with corrected time
				}
				else
				{
					startTime.replace(11, 5, to_string(timeCorrection) + ":00"); // see comment on line 208
				}
			}
			else
			{
				int timeCorrection = stoi(startTime.substr(11, 2)) + 1; // Add 1 to the hour if rounding up
				if (timeCorrection == 24) // if the hour is increaded to 24, the date needs to be pushed forward by a day and the time set to 00:00
				{
					int month = stoi(startTime.substr(3, 2));  // gets the month and day from the inputted date
					int day = stoi(startTime.substr(0, 2));
					if ((month == 12) && day == 31) // checks if the year needs to be changed
					{
						startTime.replace(6, 4, to_string(stoi(startTime.substr(6, 4)) + 1)); // increase the stored year by 1 and set the month and day to 01/01
						startTime.replace(3, 2, "01");
						startTime.replace(0, 2, "01");
					}
					else if (month == 10 && day == 31) // Oct doesn't need an extra 0 for formatting, so it must be changed differently to the other months with 31 days
					{
						startTime.replace(3, 2, "11"); // increase the month by 1 and set the day to 01
						startTime.replace(0, 2, "01");
					}
					else if ((month == 1 || month == 3 || month == 5 || month == 7 || month == 8) && day == 31) // any other months with a number <10 and with 31 days can be changed the same way
					{
						startTime.replace(3, 2, '0' + to_string(month + 1)); // increase the month by 1, adding the extra 0 for formatting, and setting the day to the 1st of the month
						startTime.replace(0, 2, "01");
					}
					else if (month == 02)
					{
						int year = stoi(startTime.substr(6, 4));
						bool leapYear = false;
						if (year % 4 == 0) // work out if the year is a leap year to determine the number of days in february
						{
							if (year % 100 == 0)
							{
								if (year % 400 == 0)
								{
									leapYear = true;
										
								}
							}
							else
							{
								leapYear = true;
							}
						}
						if (leapYear && day == 29) // if it is a leap year and the day is the 29th, change the date
						{
							startTime.replace(3, 2, "03");
							startTime.replace(0, 2, "01");
						}
						else if (!leapYear && day == 28) // if it is not a leap year and the day is the 28th, change the date
						{
							startTime.replace(3, 2, "03");
							startTime.replace(0, 2, "01");
						}
					}
					else if (month == 11 && day == 30) // checks if the month is november and the day is the last day of the month
					{
						startTime.replace(3, 2, "12"); // set the month to december and the day to the 1st of the month
						startTime.replace(0, 2, "01");
					}
					else if ((month == 4 || month == 6 || month == 9) && day == 30) // checks if the month has 30 days and the day is the last day of the month
					{
						startTime.replace(3, 2, '0' + to_string(month + 1)); // increase the month by 1, adding the extra 0 for formatting, and setting the day to the 1st of the month
						startTime.replace(0, 2, "01");
					}
					else
					{
						if (day < 10)
						{
							startTime.replace(0, 2, '0' + to_string(day + 1)); // increase the day by 1, adding the extra 0 for formatting

						}
						else
						{
							startTime.replace(0, 2, to_string(day + 1)); // increase the day by 1
						}
					}
					startTime.replace(11, 5, "00:00"); // set the time to midnight
				}
				else if (timeCorrection < 10) // checks if an extra 0 is needed for the our to have correct formatting
				{
					startTime.replace(11, 5, '0' + to_string(timeCorrection) + ":00"); // see comment on line 208
				}
				else
				{
					startTime.replace(11, 5, to_string(timeCorrection) + ":00"); // see comment on line 208
				}
			}
			cout << "Start time has been corrected to: " << startTime << endl;
		}
	}

	while (true) // loop to keep the application running until the user exits
	{
		displayMenu();  // display the main menu to the user when the application is run
		int option;
		cin >> option; // get the user input for the menu option

		switch (option)
		{
		case 1: // create a booking
			system("cls");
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