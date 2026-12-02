
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: fileOperations.cpp
 * Descripcion: Lee los datos electorales del CSV
 * y los guarda en el array de observaciones.
 */

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include "fileOperations.h"

using namespace std;

// Convierte texto a entero y verifica que sea valido.
bool parseInteger(const string &text, int &number) {
    istringstream stream(text);
    char extra;

    // Rechaza letras, decimales y valores incorrectos.
    return (stream >> number) && !(stream >> extra);
}

// Convierte texto a porcentaje valido.
bool parseShare(const string &text, double &number) {
    istringstream stream(text);
    char extra;

    // Verifica el numero y que este entre 0 y 100.
    if (!(stream >> number) || (stream >> extra)) {
        return false;
    }

    return isfinite(number) && number >= 0 && number <= 100;
}

// OPCION 8: Carga las observaciones desde el archivo CSV.
bool loadObservations(Observation data[], int capacity) {

    // Abre el archivo CSV del profesor.
    ifstream file("swingStatesDF_50.csv");

    // Verifica si el archivo se pudo abrir.
    if (!file.is_open()) {
        cout << "Could not load file!\n";
        return false;
    }

    // Crea un array temporal para proteger los datos actuales.
    Observation temp[100] = {};
    int count = 0;
    int skipped = 0;
    string line;

    // Lee la primera linea, que contiene los nombres de columnas.
    if (!getline(file, line)) {
        cout << "CSV file is empty or invalid.\n";
        return false;
    }

    // Revisa cada linea restante del archivo.
    while (getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        // Si llega al limite, cuenta los registros sobrantes.
        if (count >= capacity) {
            skipped++;
            continue;
        }

        istringstream row(line);
        string fields[7];
        string extra;

        // Separa los siete campos utilizando las comas.
        bool valid = true;

        for (int i = 0; i < 7; i++) {
            if (!getline(row, fields[i], ',')) {
                valid = false;
                break;
            }
        }

        // Detecta si hay columnas adicionales.
        if (getline(row, extra, ',')) {
            valid = false;
        }

        if (!valid) {
            cout << "Invalid CSV row.\n";
            return false;
        }

        Observation obs;

        // Convierte y valida los campos numericos.
        if (!parseInteger(fields[0], obs.id) ||
            !parseInteger(fields[3], obs.totalVotes) ||
            !parseInteger(fields[4], obs.democraticVotes) ||
            !parseInteger(fields[5], obs.republicanVotes) ||
            !parseShare(fields[6], obs.democraticShare)) {

            cout << "Invalid numeric data in CSV.\n";
            return false;
        }

        // Guarda el estado y el nombre del condado.
        obs.state = fields[1];
        obs.county = fields[2];

        // Verifica que los datos sean validos.
        if (obs.state.empty() || obs.county.empty() ||
            obs.totalVotes < 0 ||
            obs.democraticVotes < 0 ||
            obs.republicanVotes < 0) {

            cout << "Invalid observation in CSV.\n";
            return false;
        }

        // Comprueba que el ID no este repetido.
        for (int i = 0; i < count; i++) {
            if (temp[i].id == obs.id) {
                cout << "Duplicate ID in CSV.\n";
                return false;
            }
        }

        // Marca el registro como ocupado.
        obs.isEmpty = false;

        // Guarda el registro en el array temporal.
        temp[count] = obs;
        count++;
    }

    // Copia los registros cargados al array principal.
    for (int i = 0; i < capacity; i++) {
        data[i] = temp[i];
    }

    cout << "\nYour observations were successfully loaded!\n";
    cout << "Observations loaded: " << count << endl;

    if (skipped > 0) {
        cout << "Observations not loaded: " << skipped << endl;
    }

    return true;
}


/*
 * OPCION 7: Guarda los registros en el CSV.
 * Reemplaza el contenido anterior con los datos actuales.
 */
bool saveObservations(const Observation data[], int capacity) {

    cout << "\nSAVING TO FILE\n";
    cout << "---------------------------------------------------\n";

    // Abre el CSV y reemplaza su contenido anterior.
    ofstream file("swingStatesDF_50.csv");

    // Verifica si el archivo se pudo abrir.
    if (!file.is_open()) {
        cout << "Could not save to file!\n";
        return false;
    }

    // Escribe los nombres de las columnas del CSV.
    file << "id,state,county,total_votes,dem_votes,rep_votes,dem_share\n";

    // Guarda el porcentaje con dos decimales.
    file << fixed << setprecision(2);

    // Recorre todos los espacios del array.
    for (int i = 0; i < capacity; i++) {

        // Guarda solamente los registros ocupados.
        if (!data[i].isEmpty) {

            // Escribe los siete campos separados por comas.
            file << data[i].id << ","
                 << data[i].state << ","
                 << data[i].county << ","
                 << data[i].totalVotes << ","
                 << data[i].democraticVotes << ","
                 << data[i].republicanVotes << ","
                 << data[i].democraticShare << "\n";
        }
    }

    // Cierra el archivo y verifica errores.
    file.close();

    if (file.fail()) {
        cout << "Could not save to file!\n";
        return false;
    }

    cout << "Your observations were successfully saved!\n";

    return true;
}
