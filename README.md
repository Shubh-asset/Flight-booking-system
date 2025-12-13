# ✈️ Flight Booking System

A lightweight C++ command-line application for managing flight reservations with intelligent capacity management and real-time status tracking.

![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=c%2B%2B&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green.svg)
![Status](https://img.shields.io/badge/Status-Active-success.svg)

---

## 🚀 Features

- **Smart Reservation Management** - Reserve and cancel flight seats with intelligent validation
- **Capacity Control** - Handles overbooking scenarios with configurable limits (105% capacity)
- **Real-time Monitoring** - Live status updates showing reservation percentages
- **Command-line Interface** - Intuitive CLI for seamless flight management
- **Error Handling** - Comprehensive input validation and user feedback
- **Memory Efficient** - Optimized for minimal resource usage

---

## 📋 Available Commands

| Command | Description | Example |
|---------|-------------|---------|
| `Create(id, seats)` | Create a new flight | `Create 101 150` |
| `Add(id, seats)` | Reserve seats on existing flight | `Add 101 25` |
| `Cancel(id, seats)` | Cancel seat reservations | `Cancel 101 10` |
| `Delete(id)` | Remove flight from system | `Delete 101` |
| `Quit` | Exit the application | `quit` |

---

## 🛠️ How to Run

```bash
# Compile the program
g++ -o flight_booking flight_booking.cpp

# Run the application
./flight_booking
```

---

## 💡 Usage Example

```
Flight 101 : 45/150 (30%) seats reserved
Flight 102 : 78/200 (39%) seats reserved

What would you like to do?
(Add(id, seats) | Cancel(id, seats) | Create(id, seats) | Delete(id) | Quit): Create 103 180
Flight 103 created successfully.

What would you like to do?
(Add(id, seats) | Cancel(id, seats) | Create(id, seats) | Delete(id) | Quit): Add 103 50

Flight 101 : 45/150 (30%) seats reserved
Flight 102 : 78/200 (39%) seats reserved
Flight 103 : 50/180 (27%) seats reserved
```

---

## 🏗️ Architecture

- **FlightBook Class**: Core entity managing individual flight data
- **Command Parser**: Processes user inputs with robust error handling
- **Capacity Manager**: Enforces business rules including overbooking logic
- **Status Display**: Real-time reservation monitoring

### Key Components:
- **Reservation System**: Tracks seat allocations with validation
- **Capacity Controller**: Manages 105% overbooking threshold
- **Error Handler**: Provides meaningful feedback for all scenarios

---

## 📊 System Specifications

- **Maximum Flights**: 10 concurrent flights
- **Overbooking Limit**: 105% of capacity
- **Input Validation**: Comprehensive parameter checking
- **Memory Usage**: Static allocation for predictable performance

---

## 🎯 Use Cases

- ✈️ Airport reservation management
- 🎫 Event ticketing systems
- 🏨 Hotel room booking
- 🚗 Car rental management
- 📅 Appointment scheduling

---

## 🔧 Technical Highlights

- **Object-oriented Design**: Clean class-based architecture
- **Efficient Search**: Linear search algorithms for flight lookup
- **Robust Input Handling**: String parsing with validation
- **Status Reporting**: Real-time capacity monitoring
- **Error Recovery**: Graceful handling of invalid operations

---

*Built with ❤️ using modern C++ practices*

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
