# Smart Opportunistic Parcel Pickup and Delivery System

A C++/Qt desktop application that simulates an opportunistic parcel pickup and delivery system. The application matches customer pickup requests with available courier vans based on route proximity, active time windows, available capacity, and geographic distance.

## Project Overview

Traditional parcel delivery often depends on dedicated courier routes and fixed delivery schedules. This project explores an opportunistic delivery approach where existing courier vans can accept suitable pickup requests if they are already travelling near the customer’s selected pickup area.

The system provides a desktop-based simulation with separate customer, driver, and confirmation interfaces. A customer creates a pickup request, the system searches for suitable vans, and the driver can accept or reject the request. If accepted, the customer receives a confirmation with driver and pickup information.

## Main Features

* Customer pickup request form
* Pickup and drop-off area selection
* Package size and request time input
* Fragile parcel indication
* Inspection consent option
* Prohibited item confirmation
* Driver decision window
* Driver accept/reject workflow
* Customer confirmation window
* Route-based courier matching
* Time-window and capacity filtering
* Haversine distance calculation
* Score-based candidate ranking

## Matching Logic

The matching engine filters candidate vans based on:

1. Whether the van is active at the requested time
2. Whether the van has enough available capacity
3. Whether the pickup point is close enough to the van route
4. The geographic distance between the pickup location and the nearest route point

Candidate vans are ranked using a score based on distance and available capacity. Lower score values represent better matches.

## Technologies Used

* C++17
* Qt Widgets
* CMake
* Modular software design
* Event-driven GUI development
* Haversine distance calculation
* Route matching and candidate ranking

## Project Structure

```text
.
├── CMakeLists.txt
├── main.cpp
├── mainwindow.cpp / mainwindow.h / mainwindow.ui
├── customerwindow.cpp / customerwindow.h
├── driverwindow.cpp / driverwindow.h
├── driverconfirmationwindow.cpp / driverconfirmationwindow.h
├── matching_engine.cpp / matching_engine.h
├── models.h
├── sample.cpp / sample.h
└── README.md
```

## How to Run

1. Install Qt Creator with Qt Widgets support.
2. Open the project folder in Qt Creator.
3. Configure the project using CMake.
4. Build and run the application.

Alternatively, the project can be built using CMake from the command line if Qt is correctly installed and configured.

## Academic Context

This project was developed as part of the Design of Applications Systems and Services course. The goal was to design and implement a practical software prototype using C++, Qt, modular design, and application-level system logic.

## Author

Syed Yasir Ahmed
Master’s in Artificial Intelligence and Automation Engineering
University of Siena
