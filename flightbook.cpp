#include <iostream>
#include <string>
#include <stdio.h>
using namespace std;

class FlightBook
{
public:
    FlightBook(int id, int capacity, int reserved);
    void printstatus();
    bool reserveSeats(int num_of_seats);
    bool cancelReservations(int num_of_seats);
    int get_id() { return id; };

private:
    int id, reserved, capacity;
};

FlightBook ::FlightBook(int id = 0, int capacity = 0, int reserved = 0)
{
    this->id = id;
    // negative value handling
    this->capacity = (capacity > 0) ? capacity : 0;
    this->reserved = (reserved > 0) ? reserved : 0;
    if ((100 * this->reserved) > (105 * this->capacity))
    {
        this->reserved = (105 * this->capacity) / 100;
    }
}

bool FlightBook ::reserveSeats(int num_of_seats)
{
    if (num_of_seats <= 0 || (100 * (reserved + num_of_seats)) > (105 * capacity))
    {
        return false;
    }
    reserved += num_of_seats;
    return true;
}

bool FlightBook ::cancelReservations(int num_of_seats)
{
    if (num_of_seats <= 0 || reserved < num_of_seats)
    {
        return false;
    }
    reserved -= num_of_seats;
    return true;
}

void FlightBook ::printstatus()
{
    if (id != 0)
    {
        cout << "\nFlight " << this->id << " : " << this->reserved << "/" << this->capacity << " (" << (100 * reserved) / capacity << "%)" << " seats reserved";
    }
}

const int MAX_BOOKINGS = 10;

int main()
{
    FlightBook booking[MAX_BOOKINGS];

    string command = ""; // Stores input value as string
    while (command != "quit")
    {
        int seats = 0, id = 0;
        // why False by default: Assumed worst case scenario
        bool command_known = false;    // Did we recognized the command? sets to true when command is matched
        bool command_ok = false;       // Could we execute it successfully? understood but couldn't do it "Not enough seats"
        bool any_flight_valid = false; // Are there any active flights? false: no flights | true: at least one flight exist

        string error = ""; // Error message remained this "" | Cause no message is built
        for (int idx = 0; idx < MAX_BOOKINGS; ++idx)
        {
            if (booking[idx].get_id() != 0)
            {
                any_flight_valid = true;
            }
            booking[idx].printstatus();
        }
        if (!any_flight_valid)
        {
            cout << "No flights in the system" << endl;
        }

        cout << "\n\nWhat would you like to do?\n(Add(id, seats) | Cancel(id, seats) | Create(id, seats) | Delete(id) | Quit): ";
        command = ""; // Reset to empty before reading new input
        while (command == "")
        {
            getline(cin, command); // Wait for user input
        }

        if (command == "quit")
        {
            command_known = true;
            command_ok = true;
        }
        if (2 == sscanf(command.c_str(), "add %d %d", &id, &seats))
        {
            // return value: number of successfully matched and assigned items
            // Execute if we didn't get exactly 2 numbers | works on malformed and invalid commands

            command_known = true;

            if (id != 0)
            {
                // linear search algorithms
                int idx = 0;
                while (idx < MAX_BOOKINGS && booking[idx].get_id() != id) // Continue searching until the value matches with target ID
                {
                    idx++;
                }
                if (idx < MAX_BOOKINGS)
                {
                    command_ok = booking[idx].reserveSeats(seats);
                    if (!command_ok)
                    {
                        error = "capacity reached";
                    }
                }
                else
                {
                    error = string("Flight ") + to_string(id) + " not found";
                }
            }
        }

        else if (2 == sscanf(command.c_str(), "cancel %d %d", &id, &seats))
        {
            command_known = true;

            if (id != 0)
            {
                int idx = 0;
                while (idx < MAX_BOOKINGS && booking[idx].get_id() != id)
                {
                    idx++;
                }
                if (idx < MAX_BOOKINGS)
                {
                    command_ok = booking[idx].cancelReservations(seats);
                    if (!command_ok)
                    {
                        error = "not enough reservations";
                    }
                }
                else
                {
                    error = string("flight") + to_string(id) + " not found";
                }
            }
        }

        else if (2 == sscanf(command.c_str(), "create %d %d", &id, &seats))
        { // only execute if both the values successfully parsed i.e. ID and Seats
            command_known = true;
            if (id != 0)
            {
                int idx = 0;
                while (idx < MAX_BOOKINGS && booking[idx].get_id() != id)
                {
                    idx++;
                }
                if (idx < MAX_BOOKINGS)
                {
                    error = string("flight ") + to_string(id) + " already exists";
                }
                else
                {
                    idx = 0;
                    while (idx < MAX_BOOKINGS && booking[idx].get_id() != 0)
                    {
                        idx++;
                    }
                    if (idx < MAX_BOOKINGS && id != 0)
                    {
                        booking[idx] = FlightBook(id, seats);
                        command_ok = true;
                    }
                }
            }
        }
        else if (1 == sscanf(command.c_str(), "delete %d", &id))
        { // Only execute if only one value successfully parsed
            command_known = true;
            if (id != 0)
            {
                int idx = 0;
                while (idx < MAX_BOOKINGS && booking[idx].get_id() != id)
                {
                    idx++;
                }
                if (idx < MAX_BOOKINGS)
                {
                    booking[idx] = FlightBook();
                    command_ok = true;
                }
                else
                {
                    error = string("flight ") + to_string(id) + " not found";
                }
            }
        }
        if (command_known && !command_ok)
        {
            cout << "\nCannot perform this operation" << endl;
        }

        if (!command_known)
        {
            cout << "Unknown command" << endl;
        }
    }

    return 0;
}