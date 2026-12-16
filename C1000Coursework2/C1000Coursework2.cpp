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

void removeSpaces(string& userIn)
{
	for (int i = 0; i < userIn.length(); i++) // change the space in the string for a pipe
	{
		if (userIn[i] == ' ')
		{
			for (int j = i; j < userIn.length(); j++)
			{
				userIn[j] = userIn[j + 1];
			}
		}
	}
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
	vector<string> availableRooms;
	while (true)
	{
		bool correctInfo = false;
		while (!correctInfo) // loop to ensure that the data entered is correct to further prevent errors
		{
			cout << "Enter client first name: "; // Enter information for the booking
			getline(cin, firstName);
			removeSpaces(firstName); // remove any spaces that the user may have put in the string
			cout << "Enter client last name: ";
			getline(cin, lastName);
			removeSpaces(lastName);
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
				startTime = findTimeSlot(startTime, 's'); // find the timeslot that the client best fits
				endTime = findTimeSlot(endTime, 'e');
				cout << "First name: " << firstName << "\nLast name: " << lastName << "\nStart time: " << startTime << "\nEnd time: " << endTime << "\n\nis the info for the booking correct? (Y/N) "; // Ask user if data is correct with corrected timeslots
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
		booked = false; // reset booked for each room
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
					booked = true; // if a room is booked then break out of the loop and move on
					break;
				}
				else if ((bookingStart >= start && bookingStart < end) || (bookingEnd > start && bookingEnd <= end))
				{
					booked = true; // if a room is booked then break out of the loop and move on
					break;
				}
			}
		}

		if (!booked) // if a room is not booked then add it to the vector of available rooms
		{
			availableRooms.push_back(rooms[roomCounter]);
		}
	}

	if (availableRooms.size() > 0)
	{
		int correctRoom;
		for (int i = 0; i < availableRooms.size(); i++)
		{
			cout << i + 1 << ". " << availableRooms[i] << endl;
		}

		while (true)
		{
			cout << "Enter the list number of the selected room: ";
			cin >> correctRoom;
			correctRoom--;
			if (correctRoom <= availableRooms.size() && correctRoom > -1)
			{
				break;
			}
			else
			{
				cout << "\nChoose a room from inside the list" << endl;;
			}
		}
		string createBookingChoice;
		cout << "Create booking? (Y/N)" << endl;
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
			string ID = firstName[0] + lastName.substr(0, 3) + startTime.substr(11, 2) + startTime.substr(0, 2) + startTime.substr(3, 2) + availableRooms[correctRoom]; // create a booking ID based on client name, room and time of the booking
			lastName[0] = toupper(lastName[0]); // change the first letter of the last name back to uppercase for storage

			ofstream bookingCreation("bookings.csv", ios::app); // open the bookings file and add the new booking
			bookingCreation << startTime << "," << endTime << "," << ID << "," << availableRooms[correctRoom] << "," << lastName << endl;
			bookingCreation.close();
			bookings.push_back(booking(startTime, endTime, ID, availableRooms[correctRoom], lastName)); // add the new booking to the bookings vector for in application use
			cout << "booking  created, press enter to continue" << endl;
			cin;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}
	else
	{
		cout << "No rooms available for the selected time." << endl;
	}
}

void viewBooking(vector<booking> bookings)
{
	string searchInfo, startTime, endTime;
	bool exit = false;
	while (!exit) //  keep running until the user wants to return to main menu
	{
		char searchOption;
		cout << "Please choose an option\n1. View all\n2. Search by ID\n3. Search by name\n\n4. Main menu\n: "; // display menu for options and take user choice
		cin >> searchOption;

		switch (searchOption)
		{
		case '1':
			system("cls");
			for (int i = 0; i < bookings.size(); i++) // display all stored bookings to the user
			{
				bookings[i].getBookingTime(startTime, endTime);
				cout << "Booking ID: " << bookings[i].getBookingID() << "\nLast name: " << bookings[i].getLastName() << "\nRoom number: " << bookings[i].getRoomNumber() << "\nStart time: " << startTime << "\nEnd time: " << endTime << '\n' << endl;
			}
			break;
		case '2':
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			system("cls");
			cout << "Enter booking ID: "; // enter data to be searched
			getline(cin, searchInfo);

			for (int i = 0; i < bookings.size(); i++) // loop through the stored bookings, displaying all with matching information
			{
				if (searchInfo == bookings[i].getBookingID())
				{
					bookings[i].getBookingTime(startTime, endTime);
					cout << "Booking found:\nLast name: " << bookings[i].getLastName() << "\nRoom: " << bookings[i].getRoomNumber() << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << '\n' << endl;
				}
			}
			break;
		case '3':
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			system("cls");
			cout << "Enter last name: "; // enter data to be searched
			getline(cin, searchInfo);
			removeSpaces(searchInfo); // remove spaces from user input
			for (int i = 0; i < searchInfo.length(); i++) // make sure that the entered last name only has the first character as a capital
			{
				searchInfo[i] = tolower(searchInfo[i]);
			}
			searchInfo[0] = toupper(searchInfo[0]);

			for (int i = 0; i < bookings.size(); i++) // loop through stored bookings, displaying all with matching information
			{
				if (searchInfo == bookings[i].getLastName())
				{
					bookings[i].getBookingTime(startTime, endTime);
					cout << "Booking found:\nBooking ID: " << bookings[i].getBookingID() << "\nRoom: " << bookings[i].getRoomNumber() << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << '\n' << endl;
				}
			}
			break;
		case '4':
			exit = true;
			break;
		default:
			cout << "Invalid option selected" << endl;
			break;
		}
	}
}

void deleteBooking(vector<booking>& bookings)
{
	string searchInfo, startTime, endTime, choice;
	int listNum = 0; // used to display the correct list number to the user
	vector<int> bookingsNum; // stores where in the bookings vector each found booking is stored

	char searchOption;
	cout << "Please choose a search method\n1. Search by ID\n2. Search by name\n: "; // User decides how they want to search for the desired booking
	cin >> searchOption;

	switch (searchOption)
	{
	case '1':
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		system("cls");
		cout << "Enter booking ID: "; // input data to search for
		getline(cin, searchInfo);

		for (int i = 0; i < bookings.size(); i++) // loops through stored bookings displaying all with matching info
		{
			if (searchInfo == bookings[i].getBookingID())
			{
				bookings[i].getBookingTime(startTime, endTime);
				cout << "Booking " << listNum + 1 << ":\n" << "\nLast name: " << bookings[i].getLastName() << "\nRoom: " << bookings[i].getRoomNumber() << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << '\n' << endl; // if bookings are found output them to the user
				bookingsNum.push_back(i); // add the found booking's index to the vector
				listNum++;
			}
		}
		break;

	case '2':
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		system("cls");
		cout << "Enter last name: "; // input data to search for
		getline(cin, searchInfo);
		removeSpaces(searchInfo); // remove spaces from user input

		for (int i = 0; i < searchInfo.length(); i++) // make sure that the entered last name only has the first character as a capital
		{
			searchInfo[i] = tolower(searchInfo[i]);
		}
		searchInfo[0] = toupper(searchInfo[0]);

		for (int i = 0; i < bookings.size(); i++) // loop through stored bookings, displaying all with matching info
		{
			if (searchInfo == bookings[i].getLastName())
			{
				bookings[i].getBookingTime(startTime, endTime);
				cout << "Booking " << listNum + 1 << ":\n" << "Booking ID: " << bookings[i].getBookingID() << "\nRoom: " << bookings[i].getRoomNumber() << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << '\n' << endl; // if bookings are found output them to the user
				bookingsNum.push_back(i); // add the found booking's index to the vector
				listNum++;
			}
		}
		break;

	default:
		cout << "Invalid option selected" << endl; // if the user enters an invalid option print this
		break;
	}

	if (bookingsNum.size() == 0)
	{
		cout << "No bookings found, press enter to continue" << endl; // if there are no bookings found tell the user
		cin;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	else if (bookingsNum.size() == 1) // if there is only one booking in the list then the user doesn't need to select one
	{
		cout << "Are you sure you would like to delete this booking? (Y/N)" << endl; // double check that this is the correct booking
		cin >> choice;

		if (toupper(choice[0]) == 'Y')
		{
			bookings.erase(bookings.begin() + bookingsNum[0]); // delete the booking from the vector
			ofstream deleteBooking("bookings.csv");
			for (int i = 0; i < bookings.size(); i++) // clear the save file and rewrite the bookings into it now that the selected one has been deleted
			{
				bookings[i].getBookingTime(startTime, endTime);
				deleteBooking << startTime << "," << endTime << "," << bookings[i].getBookingID() << "," << bookings[i].getRoomNumber() << "," << bookings[i].getLastName() << endl;
			}
			deleteBooking.close();
		}
	}
	else
	{
		bool inRange;
		int correctBooking, correctIndex;
		do
		{
			cout << "Enter the number of the correct booking: "; // if there is more than one found booking then the user must select the correct one
			cin >> correctBooking;

			if (correctBooking <= bookingsNum.size()) // check that the selected booking is inside the range of the list
			{
				inRange = true;
			}
			else
			{
				inRange = false;
			}
		} while (!inRange);
		
		system("cls");
		correctIndex = bookingsNum[correctBooking - 1]; // find the index of the booking in the bookings vector
		bookings[correctIndex].getBookingTime(startTime, endTime);

		cout << "Booking ID: " << bookings[correctIndex].getBookingID() << "\nStart time: " << dateTimeFormat(startTime, 's') << "\nEnd time: " << dateTimeFormat(endTime, 's') << "\nRoom number: " << bookings[correctIndex].getRoomNumber() << "\nLast name: " << bookings[correctIndex].getLastName() << "\n\nAre you sure you want to delete this booking? (Y/N)" << endl; // check that the user has selected the correct booking
		cin >> choice;

		if (toupper(choice[0]) == 'Y')
		{
			bookings.erase(bookings.begin() + bookingsNum[correctIndex]); // remove the selected booking from the vector
			ofstream deleteBooking("bookings.csv");
			for (int i = 0; i < bookings.size(); i++) // clear the save file and rewrite the bookings into it now that the selected one has been deleted
			{
				bookings[i].getBookingTime(startTime, endTime);
				deleteBooking << startTime << "," << endTime << "," << bookings[i].getBookingID() << "," << bookings[i].getRoomNumber() << "," << bookings[i].getLastName() << endl;
			}
			deleteBooking.close();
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
		cout << "no rooms found, please enter the number of rooms to create: "; // ask the user how many rooms there are
		cin >> numOfRooms;  
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		for (int i = 0; i < numOfRooms; i++)
		{
			cout << "Room number:" << endl;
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

	bool invalidOption = false;
	while (true) // loop to keep the application running until the user exits
	{
		if (!invalidOption) // only clear the console if the error message for an invalid option isn't being displayed
		{
			system("cls");
		}

		invalidOption = false; // reset invalid option
		displayMenu();  // display the main menu to the user when the application is run
		string userSelection;
		char option;
		bool exit = false;
		cin >> userSelection; // get the user input for the menu option
		if (userSelection.length() > 1)
		{
			cout << "Only select one option" << endl;
			invalidOption = true;
			continue;
		}
		else
		{
			option = userSelection[0];
		}

		switch (option)
		{
		case '1': // create a booking
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear the input buffer for the first input of the function 
			system("cls");
			createBooking(bookings, rooms);
			break;
		case '2': // delete a booking
			system("cls");
			deleteBooking(bookings);
			break;
		case '3': // view a booking
			system("cls");
			viewBooking(bookings);
			break;
		case '4': // exit the application
			exit = true;
			break;
		default: // invalid input
			system("cls");
			cout << "Invalid option, try again." << endl;
			invalidOption = true; // used to keep the error message on screen
			break;
		}

		if (exit) // if the user selected to exit, close the application
		{
			break;
		}
	}
}