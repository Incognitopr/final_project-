
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: observationOperations.cpp
 * Descripcion: Permite mostrar, buscar, agregar
 * y eliminar registros electorales.
 */

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cmath>
#include "observationOperations.h"

using namespace std;

const int MAX_OBSERVATIONS = 100;

// Lee un numero entero y verifica que sea valido.
int readInteger(string message, bool allowNegative = false) {
    string input;
    int number;
    char extra;

    while (true) {
        cout << message;
        if (!getline(cin, input)) {
            return 0;
        }

        // Convierte el texto para verificar el numero.
        istringstream stream(input);

        // Rechaza letras, decimales y numeros invalidos.
        if (!(stream >> number) || (stream >> extra)) {
            cout << "Invalid input. Enter a whole number.\n";
            continue;
        }

        // Verifica si se permiten numeros negativos.
        if (!allowNegative && number < 0) {
            cout << "Number cannot be negative.\n";
            continue;
        }

        return number;
    }
}

// Lee un porcentaje entre 0 y 100.
double readShare() {
    string input;
    double number;
    char extra;

    while (true) {
        cout << "Enter Democratic Share: ";
        if (!getline(cin, input)) {
            return 0.0;
        }

        istringstream stream(input);

        // Verifica que sea un porcentaje valido.
        if (!(stream >> number) || (stream >> extra) ||
            !isfinite(number) || number < 0 || number > 100) {
            cout << "Invalid percentage. Enter 0 to 100.\n";
            continue;
        }

        return number;
    }
}

// Lee texto y evita campos vacios.
string readText(string message) {
    string input;

    while (true) {
        cout << message;
        if (!getline(cin, input)) {
            return "";
        }

        // Verifica que el texto tenga contenido.
        if (input.find_first_not_of(" \t\r") != string::npos) {
            return input;
        }

        cout << "This field cannot be empty.\n";
    }
}

// Busca un registro por su ID.
int findObservationById(const Observation data[], int id) {

    // Recorre los 100 espacios buscando el ID.
    for (int i = 0; i < MAX_OBSERVATIONS; i++) {

        // Comprueba que este ocupado y que el ID coincida.
        if (!data[i].isEmpty && data[i].id == id) {
            return i;
        }
    }

    // -1 significa que no encontro el registro.
    return -1;
}

// Busca el primer espacio vacio disponible.
int findEmptySlot(const Observation data[]) {

    // Recorre el array buscando un espacio libre.
    for (int i = 0; i < MAX_OBSERVATIONS; i++) {

        if (data[i].isEmpty) {
            return i;
        }
    }

    // -1 significa que el array esta lleno.
    return -1;
}

// Muestra los titulos de las columnas.
void displayTableHeader() {
    cout << left
         << setw(8) << "ID"
         << setw(8) << "STATE"
         << setw(24) << "COUNTY"
         << setw(15) << "TOTAL VOTES"
         << setw(15) << "DEM VOTES"
         << setw(15) << "REP VOTES"
         << setw(12) << "DEM SHARE"
         << endl;

    cout << string(97, '-') << endl;
}

// Muestra una fila con los datos de un registro.
void displayTableRow(const Observation &obs) {
    cout << left
         << setw(8) << obs.id
         << setw(8) << obs.state
         << setw(24) << obs.county
         << setw(15) << obs.totalVotes
         << setw(15) << obs.democraticVotes
         << setw(15) << obs.republicanVotes
         << setw(12) << fixed << setprecision(2)
         << obs.democraticShare
         << endl;
}

// Muestra un solo registro con todos sus datos.
void displayObservation(const Observation &obs) {
    cout << "\nID: " << obs.id << endl;
    cout << "State: " << obs.state << endl;
    cout << "County: " << obs.county << endl;
    cout << "Total Votes: " << obs.totalVotes << endl;
    cout << "Democratic Votes: " << obs.democraticVotes << endl;
    cout << "Republican Votes: " << obs.republicanVotes << endl;
    cout << "Democratic Share: "
         << fixed << setprecision(2)
         << obs.democraticShare << endl;
}

// OPCION 1: Muestra todos los registros ocupados.
void displayAllObservations(const Observation data[]) {

    int count = 0;

    cout << "\nDISPLAY DATA FRAME\n";

    displayTableHeader();

    // Recorre el array y muestra solo los ocupados.
    for (int i = 0; i < MAX_OBSERVATIONS; i++) {

        if (!data[i].isEmpty) {
            displayTableRow(data[i]);
            count++;
        }
    }

    if (count == 0) {
        cout << "The Data Frame is empty.\n";
    }

    cout << "\nObservations displayed: " << count << endl;
}

// OPCION 2: Busca y muestra un registro por ID.
void searchObservation(const Observation data[]) {

    cout << "\nDISPLAYING AN OBSERVATION\n";

    int id = readInteger("Enter observation ID: ", true);

    // Busca la posicion del ID solicitado.
    int position = findObservationById(data, id);

    if (position == -1) {
        cout << "Observation not found.\n";
        return;
    }

    // Muestra el registro encontrado.
    displayObservation(data[position]);
}

// OPCION 3: Agrega un registro nuevo.
void addObservation(Observation data[]) {

    cout << "\nADDING AN OBSERVATION\n";

    // Busca un espacio disponible.
    int emptySlot = findEmptySlot(data);

    if (emptySlot == -1) {
        cout << "Your Data Frame is full!\n";
        return;
    }

    Observation newObs;

    newObs.id = readInteger("Enter ID: ", true);

    // Evita agregar IDs repetidos.
    if (findObservationById(data, newObs.id) != -1) {
        cout << "Duplicate ID. Observation not added.\n";
        return;
    }

    // Solicita los datos del nuevo registro.
    newObs.state = readText("Enter State: ");
    newObs.county = readText("Enter County: ");

    newObs.totalVotes =
        readInteger("Enter Total Votes: ");

    newObs.democraticVotes =
        readInteger("Enter Democratic Votes: ");

    newObs.republicanVotes =
        readInteger("Enter Republican Votes: ");

    newObs.democraticShare = readShare();

    // Marca el espacio como ocupado.
    newObs.isEmpty = false;

    // Guarda el registro en el espacio disponible.
    data[emptySlot] = newObs;

    cout << "\nObservation successfully added.\n";
    cout << "Observation ID: " << newObs.id << endl;
}

// OPCION 4: Elimina un registro utilizando su ID.
void deleteObservation(Observation data[]) {

    cout << "\nDELETING AN OBSERVATION\n";

    int id = readInteger("Enter ID to delete: ", true);

    // Busca el registro que se quiere eliminar.
    int position = findObservationById(data, id);

    if (position == -1) {
        cout << "Observation not found.\n";
        return;
    }

    // Muestra la informacion antes de eliminarlo.
    cout << "Deleting "
         << data[position].state << ", "
         << data[position].county << ", "
         << data[position].totalVotes << "...\n";

    // Libera el espacio para utilizarlo otra vez.
    data[position].isEmpty = true;

    cout << "Done! Observation deleted.\n";
}

// OPCION 5: Busca y muestra los registros de un estado.
void findObservationsByState(const Observation data[]) {

    cout << "\nFINDING OBSERVATIONS BY STATE\n";
    cout << "----------------------------------------\n";

    // Pide al usuario el estado que desea buscar.
    string stateName = readText("Enter STATE name: ");

    // Cuenta cuantos registros coinciden con el estado.
    int count = 0;

    // Recorre los 100 espacios del array.
    for (int i = 0; i < MAX_OBSERVATIONS; i++) {

        // Verifica que el espacio este ocupado y el estado coincida.
        if (!data[i].isEmpty && data[i].state == stateName) {

            // Muestra los titulos solo para la primera coincidencia.
            if (count == 0) {
                displayTableHeader();
            }

            // Muestra los datos del registro encontrado.
            displayTableRow(data[i]);

            // Aumenta la cantidad de coincidencias.
            count++;
        }
    }

    // Si no encontro registros, muestra un mensaje.
    if (count == 0) {
        cout << "Did not find any observation with that state!\n";
    }

    cout << "----------------------------------------\n";
};

// OPCION 6: Busca y muestra los registros de un condado.
void findObservationsByCounty(const Observation data[]) {

    cout << "\nFINDING OBSERVATIONS BY COUNTY NAME\n";
    cout << "----------------------------------------\n";

    // Guarda el nombre completo del condado.
    string countyName = readText("Enter the county name: ");

    // Cuenta cuantos registros encontramos.
    int count = 0;

    // Recorre las 100 posiciones del array.
    for (int i = 0; i < MAX_OBSERVATIONS; i++) {

        // Verifica que el registro este ocupado y el nombre coincida.
        if (!data[i].isEmpty && data[i].county == countyName) {

            // Muestra el encabezado solo la primera vez.
            if (count == 0) {
                displayTableHeader();
            }

            // Muestra los datos del condado encontrado.
            displayTableRow(data[i]);

            // Suma uno al contador de coincidencias.
            count++;
        }
    }

    // Si no encuentra registros, muestra un mensaje.
    if (count == 0) {
        cout << "Did not find any observation associated "
             << "with that county name!\n";
    }

    cout << "----------------------------------------\n";
}



