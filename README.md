# Smart Ride-Hailing-Project

A console-based **Smart Ride-Hailing System** built in **C++** using Object-Oriented Programming (OOP) principles. It calculates ride fares in **PKR** across multiple vehicle types, applies peak-hour surge multipliers and optional AC charges for cars, validates user inputs, and displays a ride receipt along with a session summary.

## Features & Modules

- **OOP Class Hierarchy (`Vehicle`, `Bike`, `Rickshaw`, `Car`):**
  - Abstract `Vehicle` base class with virtual destructor, rating validation (`0.0` – `5.0`), getters, and pure virtual `calculateFare(...)`.
  - `Bike`: Base `PKR 60`, `PKR 20/km`, and reduced `1.225x` peak-hour surge.
  - `Rickshaw`: Base `PKR 120`, `PKR 35/km`, and `1.30x` peak-hour surge.
  - `Car`: Base `PKR 250`, `PKR 60/km`, optional AC (`PKR 80` flat + `PKR 12/km`), and `1.30x` peak-hour surge.
- **Input Validation (`InputValidator`):** Validates vehicle choice (`1`–`3`), distance (`0.5` – `500.0` km), driver rating (`0.0` – `5.0`), and `y/n` prompts while clearing invalid stream inputs.
- **Ride Engine (`RideEngine`):** Creates and cleans up `Vehicle` instances, processes fares, and tracks total rides, total revenue, and average driver rating.
- **Console UI (`ConsoleUI`):** Displays the welcome banner, vehicle menu, formatted fare receipt, and exit message.

