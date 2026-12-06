#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include <ctime>
using namespace std;

class booking
{
private:
	string startTime, endTime, bookingID, roomNumber, lastName;

public:
	booking() // Defualt and custom constructor for booking class
	{
		startTime = "";
		endTime = "";
		roomNumber = "";
		bookingID = "";
		lastName = "";
	}

	booking(string sT, string eT, string ID, string rN, string lN)
	{
		startTime = sT;
		endTime = eT;
		bookingID = ID;
		roomNumber = rN;
		lastName = lN;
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

	string getLastName()
	{
		return lastName;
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
	cout << "3. View a booking\n" << endl;
	cout << "4. Exit" << endl;
	cout << ": ";
}

string dateTimeFormat(string time, char converstionType) // function to remove spaces from a string for date formatting
{
	if (converstionType == 'p') // check if the string is being formatted to add a space or a pipe
	{
		for (int i = 0; i < time.length(); i++) // change the space in the string for a pipe
		{
			if (time[i] == ' ')
			{
				time[i] = '|';
			}
		}
	}
	else
	{
		for (int i = 0; i < time.length(); i++) // change the pipe character in the string to a space
		{
			if (time[i] == '|')
			{
				time[i] = ' ';
			}
		}
	}
	
	return time;
}

string findTimeSlot(string time, char startOrEnd)
{
	if (stoi(time.substr(11, 2)) % 2 != 0) // Check if the selected time fits into 2 hour time slots
	{
		if (startOrEnd == 's') // Checks if the hour should be rounded up our down
		{
			int timeCorrection = stoi(time.substr(11, 2)) - 1; // subtract 1 from the hour if rounding down
			if (timeCorrection < 10) //  if the hour is less than 10, an extra 0 needs to be added so the format is correct
			{
				time.replace(11, 5, "0" + to_string(timeCorrection) + ":00"); // replace the hour and minute with corrected time
			}
			else
			{
				time.replace(11, 5, to_string(timeCorrection) + ":00"); // see comment on line 208
			}
		}
		else
		{
			int timeCorrection = stoi(time.substr(11, 2)) + 1; // Add 1 to the hour if rounding up
			if (timeCorrection == 24) // if the hour is increaded to 24, the date needs to be pushed forward by a day and the time set to 00:00
			{
				int month = stoi(time.substr(3, 2));  // gets the month and day from the inputted date
				int day = stoi(time.substr(0, 2));
				if ((month == 12) && day == 31) // checks if the year needs to be changed
				{
					time.replace(6, 4, to_string(stoi(time.substr(6, 4)) + 1)); // increase the stored year by 1 and set the month and day to 01/01
					time.replace(3, 2, "01");
					time.replace(0, 2, "01");
				}
				else if (month == 10 && day == 31) // Oct doesn't need an extra 0 for formatting, so it must be changed differently to the other months with 31 days
				{
					time.replace(3, 2, "11"); // increase the month by 1 and set the day to 01
					time.replace(0, 2, "01");
				}
				else if ((month == 1 || month == 3 || month == 5 || month == 7 || month == 8) && day == 31) // any other months with a number <10 and with 31 days can be changed the same way
				{
					time.replace(3, 2, '0' + to_string(month + 1)); // increase the month by 1, adding the extra 0 for formatting, and setting the day to the 1st of the month
					time.replace(0, 2, "01");
				}
				else if (month == 02)
				{
					int year = stoi(time.substr(6, 4));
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
						time.replace(3, 2, "03");
						time.replace(0, 2, "01");
					}
					else if (!leapYear && day == 28) // if it is not a leap year and the day is the 28th, change the date
					{
						time.replace(3, 2, "03");
						time.replace(0, 2, "01");
					}
				}
				else if (month == 11 && day == 30) // checks if the month is november and the day is the last day of the month
				{
					time.replace(3, 2, "12"); // set the month to december and the day to the 1st of the month
					time.replace(0, 2, "01");
				}
				else if ((month == 4 || month == 6 || month == 9) && day == 30) // checks if the month has 30 days and the day is the last day of the month
				{
					time.replace(3, 2, '0' + to_string(month + 1)); // increase the month by 1, adding the extra 0 for formatting, and setting the day to the 1st of the month
					time.replace(0, 2, "01");
				}
				else
				{
					if (day < 10)
					{
						time.replace(0, 2, '0' + to_string(day + 1)); // increase the day by 1, adding the extra 0 for formatting

					}
					else
					{
						time.replace(0, 2, to_string(day + 1)); // increase the day by 1
					}
				}
				time.replace(11, 5, "00:00"); // set the time to midnight
			}
			else if (timeCorrection < 10) // checks if an extra 0 is needed for the our to have correct formatting
			{
				time.replace(11, 5, '0' + to_string(timeCorrection) + ":00"); // see comment on line 208
			}
			else
			{
				time.replace(11, 5, to_string(timeCorrection) + ":00"); // see comment on line 208
			}
		}
	}
	else
	{
		time.replace(14, 2, "00");
	}
	return time;
}

void createBooking(vector<booking>& bookings, vector<string> rooms) // function to create a booking
{
	string firstName, lastName, startTime, endTime, bookingID;
	time_t start, end;
	bool booked;
	while (true)
	{
		bool correctInfo = false;
		while (!correctInfo) // loop to ensure that the data entered is correct to further prevent errors
		{
			cout << "Enter client first name: "; // Enter information for the booking
			getline(cin, firstName);
			cout << "Enter client last name: ";
			getline(cin, lastName);
			cout << "Enter start date and time (dd/mm/yyyy hh:mm) (24hr): ";
			getline(cin, startTime);
			cout << "Enter end date and time (dd/mm/yyyy hh:mm) (24hr): ";
			getline(cin, endTime);

			if (startTime.length() != 16 || endTime.length() != 16) // check that both start and end times are correct
			{
				if (startTime.length() != 16) // if one or both of the booking times are incorrect then output the corresponding message
				{
					cout << "Start time for the booking is incorrect, please try again." << endl;
				}
				if (endTime.length() != 16)
				{
					cout << "End time for the booking is incorrect, please try again." << endl;
				}

				cout << "\n\n" << endl;
			}
			else if (startTime[2] != '/' || endTime[2] != '/' || startTime[5] != '/' || endTime[5] != '/' || startTime[13] != ':' || endTime[13] != ':') // check that the dates are entered int the correct format
			{
				cout << "please ensure dates are formatted correctly\n\n" << endl;
			}
			else
			{
				system("cls");
				string isCorrect;
				cout << "First name: " << firstName << "\nLast name: " << lastName << "\nStart time: " << startTime << "\nEnd time: " << endTime << "\n\nis the entered info correct? (Y/N) "; // Ask user if data is correct as a final check
				getline(cin, isCorrect);
				if (toupper(isCorrect[0]) == 'Y')
				{
					correctInfo = true;
				}
			}
		}

		system("cls");
		dateTimeFormat(startTime, 'p'); // format the start and end times to replace space with |
		dateTimeFormat(endTime, 'p');
		startTime = findTimeSlot(startTime, 's'); // find the timeslot that the client best fits
		endTime = findTimeSlot(endTime, 'e');
		start = convertToTime(startTime); // convert the start and end times to time format
		end = convertToTime(endTime);

		if (end <= start) // check that the booking is entered to finish after it starts
		{
			cout << "End time for booking is before or at the same time as start time" << "\nStart time: " << startTime << "\nEnd time: " << endTime << endl;
		}
		else // if everything is correct move on to find a room
		{
			break;
		}
	}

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

				if ((start >= bookingStart && start < bookingEnd) || (end > bookingStart && end <= bookingEnd))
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
			string createBookingChoice;
			cout << "Room: " << rooms[roomCounter] << " is available, create booking? (Y/N)" << endl;
			cin >> createBookingChoice;
			if (toupper(createBookingChoice[0]) == 'Y')
			{
				startTime = dateTimeFormat(startTime, 'p'); // format the start and end times to replace space with | for storage
				endTime = dateTimeFormat(endTime, 'p');
				
				for (int i = 0; i < lastName.length(); i++) // make sure that the client's last name is stored in lowercase to create the ID
				{
					lastName[i] = tolower(lastName[i]);
				}
				firstName[0] = tolower(firstName[0]); // make sure that the first letter of the first name is stored in lowercase to create the ID
				string ID = firstName[0] + lastName.substr(0, 3) + startTime.substr(11, 2) + startTime.substr(0, 2) + startTime.substr(3, 2) + rooms[roomCounter][0]; // create a booking ID based on client name, room and time of the booking
				lastName[0] = toupper(lastName[0]); // change the first letter of the last name back to uppercase for storage

				ofstream bookingCreation("bookings.csv", ios::app); // open the bookings file and add the new booking
				bookingCreation << startTime << "," << endTime << "," << ID << "," << rooms[roomCounter] << "," << lastName << endl;
				bookingCreation.close();
				bookings.push_back(booking(startTime, endTime, ID, rooms[roomCounter], lastName)); // add the new booking to the bookings vector for in application use
				cout << "booking  created, press enter to continue" << endl;
				cin;
				cin.ignore(1000, '\n');
				break;
			}
		}
	}
	if (booked)
	{
		cout << "No rooms available for the selected time." << endl;
	}
}

void viewBooking(vector<booking> bookings, vector<string> rooms)
{
	string searchInfo, startTime, endTime;
	bool exit = false;
	while (!exit)
	{
		char searchOption;
		cout << "Please choose a search method\n1. Search by ID\n2. Search by name\n\n3. Main menu\n: ";
		cin >> searchOption;

		switch (searchOption)
		{
		case '1':
			cin.ignore(1000, '\n');
			system("cls");
			cout << "Enter booking ID: ";
			getline(cin, searchInfo);

			for (int i = 0; i < bookings.size(); i++)
			{
				if (searchInfo == bookings[i].getBookingID())
				{
					bookings[i].getBookingTime(startTime, endTime);
					cout << "Booking found:\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << "\nRoom: " << bookings[i].getRoomNumber() << "\nLast name: " << bookings[i].getLastName() << '\n' << endl;
				}
			}
			break;
		case '2':
			cin.ignore(1000, '\n');
			system("cls");
			cout << "Enter last name: ";
			getline(cin, searchInfo);

			for (int i = 0; i < bookings.size(); i++)
			{
				if (searchInfo == bookings[i].getLastName())
				{
					bookings[i].getBookingTime(startTime, endTime);
					cout << "Booking found:\nBooking ID: " << bookings[i].getBookingID() << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << "\nRoom: " << bookings[i].getRoomNumber() << '\n' << endl;
				}
			}
			break;
		case '3':
			exit = true;
			break;
		default:
			cout << "Invalid option selected" << endl;
			break;
		}
	}
}

void deleteBooking(vector<booking>& bookings, vector<string> rooms)
{
	string searchInfo, startTime, endTime;
	int listNum = 0;
	vector<booking> foundBookings;
	vector<int> foundBookingsNum;
	vector<int> bookingsNum;
	while (true)
	{
		char searchOption;
		cout << "Please choose a search method\n1. Search by ID\n2. Search by name\n: ";
		cin >> searchOption;

		switch (searchOption)
		{
		case '1':
			cin.ignore(1000, '\n');
			system("cls");
			cout << "Enter booking ID: ";
			getline(cin, searchInfo);

			for (int i = 0; i < bookings.size(); i++)
			{
				if (searchInfo == bookings[i].getBookingID())
				{
					bookings[i].getBookingTime(startTime, endTime);
					cout << "Booking " << listNum + 1 << ":\n" << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << "\nRoom: " << bookings[i].getRoomNumber() << "\nLast name: " << bookings[i].getLastName() << '\n' << endl;
					bookingsNum.push_back(i);
					listNum++;
					foundBookingsNum.push_back(listNum);
				}
			}
			break;
		case '2':
			cin.ignore(1000, '\n');
			system("cls");
			cout << "Enter last name: ";
			getline(cin, searchInfo);

			for (int i = 0; i < bookings.size(); i++)
			{
				if (searchInfo == bookings[i].getLastName())
				{
					bookings[i].getBookingTime(startTime, endTime);
					cout << "Booking " << listNum + 1 << ":\n" << "Booking found:\nBooking ID: " << bookings[i].getBookingID() << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << "\nRoom: " << bookings[i].getRoomNumber() << '\n' << endl;
					bookingsNum.push_back(i);
					listNum++;
					foundBookingsNum.push_back(listNum);
				}
			}
			break;
		default:
			cout << "Invalid option selected" << endl;
			break;
		}

		if (bookingsNum.size() == 0)
		{
			cout << "No bookings found, try again" << endl;
		}
		else
		{
			if (bookingsNum.size() == 1)
			{
				string choice;
				cout << "Are you sure you would like to delete this booking? (Y/N)" << endl;
				cin >> choice;
				if (toupper(choice[0]) == 'Y')
				{
					bookings.erase(bookings.begin() + bookingsNum[0]);
					ofstream deleteBooking("bookings.csv");
					for (int i = 0; i < bookings.size(); i++)
					{
						bookings[i].getBookingTime(startTime, endTime);
						deleteBooking << startTime << "," << endTime << "," << bookings[i].getBookingID() << "," << bookings[i].getRoomNumber() << "," << bookings[i].getLastName() << endl;
					}
					deleteBooking.close();
				}
			}
		}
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
	string line, lineSplitter, startTime, endTime, bookingID, roomNumber, lastName;
	ifstream roomsFile("rooms.txt");
	while (getline(roomsFile, line))
	{
		rooms.push_back(line);
	}
	roomsFile.close();

	ifstream bookingsFile("bookings.csv"); // take the bookings from the save file and store them in the bookings vector for in application use
	while (getline(bookingsFile, line))
	{
		istringstream lineStream(line); // split the line containing the booking into individual parts to create the object
		getline(lineStream, startTime, ',');
		getline(lineStream, endTime, ',');
		getline(lineStream, bookingID, ',');
		getline(lineStream, roomNumber, ',');
		getline(lineStream, lastName, ',');
		bookings.push_back(booking(startTime, endTime, bookingID, roomNumber, lastName));
	}
	bookingsFile.close();

	while (true) // loop to keep the application running until the user exits
	{
		system("cls");
		displayMenu();  // display the main menu to the user when the application is run
		char option;
		bool exit = false;
		cin >> option; // get the user input for the menu option

		switch (option)
		{
		case '1': // create a booking
			cin.ignore(1000, '\n'); // clear the input buffer for the first input of the function 
			system("cls");
			createBooking(bookings, rooms);
			break;
		case '2': // delete a booking
			system("cls");
			deleteBooking(bookings, rooms);
			break;
		case '3': // view a booking
			system("cls");
			viewBooking(bookings, rooms);
			break;
		case '4': // exit the application
			exit = true;
			break;
		default: // invalid input
			cout << "Invalid option, please try again." << endl;
			break;
		}

		if (exit) // if the user selected to exit, close the application
		{
			break;
		}
	}
}