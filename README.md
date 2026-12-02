# CoRe Data Analyzer

## Authors

- Francisco Martinez Cruz
- Joandry Irizarry Roman

## Course

COEN 2210 - Introduction to Programming

---

# Project Description

CoRe Data Analyzer is a C++ console application designed to manage and analyze election observation data stored in CSV format.

The application allows users to:

- Display all observations.
- Search observations by ID.
- Add observations.
- Delete observations.
- Search by state.
- Search by county.
- Save data to a CSV file.
- Load data from a CSV file.
- Generate a histogram.
- Calculate measures of central tendency (mean, median, and mode).

---

# Project Files

## Source Files

- main.cpp
- menu.cpp
- statistics.cpp
- histogram.cpp
- fileOperations.cpp
- observationOperations.cpp

## Header File

- observation.h

## Data File

- swingStatesDF_50.csv

---

# Requirements

The following software is required:

- Visual Studio Code
- G++ Compiler

---

# Compiling and Running on Windows

## Step 1

Open the project folder in Visual Studio Code.

## Step 2

Open a terminal:

Terminal → New Terminal

## Step 3

Compile the project:

```bash
g++ main.cpp menu.cpp statistics.cpp histogram.cpp fileOperations.cpp observationOperations.cpp -o CoReDataAnalyzer
```

## Step 4

Run the executable:

```bash
.\CoReDataAnalyzer.exe
```

---

# Compiling and Running on macOS

## Step 1

Open the project folder in Visual Studio Code.

## Step 2

Open a terminal:

Terminal → New Terminal

## Step 3

Compile the project:

```bash
g++ main.cpp menu.cpp statistics.cpp histogram.cpp fileOperations.cpp observationOperations.cpp -o CoReDataAnalyzer
```

## Step 4

Run the executable:

```bash
./CoReDataAnalyzer
```

---

# Notes

- The file `swingStatesDF_50.csv` must remain in the same directory as the executable.
- The program supports a maximum of 100 observations.
- Input validation is implemented throughout the application.
- Data is stored using a fixed size array of Observation structures.
- The application is menu driven and continues running until the Exit option is selected.

---

# Program Structure

The project demonstrates the use of:

- Functions
- Structures
- Arrays
- File Input/Output
- Modular Programming
- Input Validation
- Searching Algorithms
- Statistical Analysis
- Histograms

---

# Exit

Select menu option **11** to close the application.

Thank you for using CoRe Data Analyzer.