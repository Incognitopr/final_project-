
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: statistics.cpp
 * Descripcion: Calcula el promedio, la mediana
 * y la moda de los datos electorales.
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include "statistics.h"

using namespace std;

// OPCION 10: Calcula las medidas de tendencia central.
void calculateStatistics(const Observation data[], int capacity) {

    cout << "\nMEASURES OF CENTRAL TENDENCY BY COLUMN\n";
    cout << "---------------------------------------------------\n";

    // Guarda la columna seleccionada por el usuario.
    string columnName;

    cout << "Enter COLUMN name: ";
    if (!getline(cin, columnName)) {
        return;
    }

    // Verifica que la columna sea una de las permitidas.
    if (columnName != "total_votes" &&
        columnName != "dem_votes" &&
        columnName != "rep_votes" &&
        columnName != "dem_share") {

        cout << "The selected column name is not valid!\n";
        return;
    }

    // Array temporal para guardar los valores numericos.
    double values[100] = {};

    // Cuenta cuantos registros estan ocupados.
    int count = 0;

    // Recorre los registros del array original.
    for (int i = 0; i < capacity; i++) {

        // Ignora los espacios vacios.
        if (data[i].isEmpty) {
            continue;
        }

        // Guarda el valor de la columna seleccionada.
        if (columnName == "total_votes") {
            values[count] = data[i].totalVotes;
        }
        else if (columnName == "dem_votes") {
            values[count] = data[i].democraticVotes;
        }
        else if (columnName == "rep_votes") {
            values[count] = data[i].republicanVotes;
        }
        else {
            values[count] = data[i].democraticShare;
        }

        // Aumenta el contador de registros.
        count++;
    }

    // Comprueba que existan datos para calcular.
    if (count == 0) {
        cout << "The Data Frame is empty!\n";
        return;
    }

    // Calcula la suma de todos los valores.
    double sum = 0;

    for (int i = 0; i < count; i++) {
        sum += values[i];
    }

    // MEAN: Divide la suma entre la cantidad de datos.
    double mean = sum / count;

    // Ordena una copia de los valores con Bubble Sort.
    for (int i = 0; i < count - 1; i++) {

        for (int j = 0; j < count - i - 1; j++) {

            // Intercambia dos valores si estan desordenados.
            if (values[j] > values[j + 1]) {

                double temp = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }

    // MEDIAN: Guarda el valor central.
    double median;

    // Si la cantidad es par, promedia los dos centrales.
    if (count % 2 == 0) {
        median = (values[count / 2 - 1] +
                  values[count / 2]) / 2.0;
    }
    else {
        // Si es impar, utiliza el valor del centro.
        median = values[count / 2];
    }

    // MODE: Busca la frecuencia mayor.
    int maxFrequency = 1;

    // Recorre los valores ordenados.
    for (int i = 0; i < count; ) {

        int frequency = 1;

        // Cuenta cuantas veces se repite un valor.
        while (i + frequency < count &&
               values[i] == values[i + frequency]) {
            frequency++;
        }

        // Actualiza la frecuencia mayor encontrada.
        if (frequency > maxFrequency) {
            maxFrequency = frequency;
        }

        // Avanza hasta el proximo valor diferente.
        i += frequency;
    }

    // Muestra el promedio y la mediana.
    cout << "---------------------------------------------------\n";
    cout << "COLUMN : " << columnName << endl;

    cout << fixed << setprecision(2);
    cout << "MEAN : " << mean << endl;
    cout << "MEDIAN : " << median << endl;

    cout << "MODE : ";

    // Si ningun valor se repite, no existe moda.
    if (maxFrequency == 1) {
        cout << "N/A" << endl;
    }
    else {

        bool firstMode = true;

        // Recorre los valores para mostrar todas las modas.
        for (int i = 0; i < count; ) {

            int frequency = 1;

            while (i + frequency < count &&
                   values[i] == values[i + frequency]) {
                frequency++;
            }

            // Muestra solo los valores con frecuencia maxima.
            if (frequency == maxFrequency) {

                if (!firstMode) {
                    cout << ", ";
                }

                cout << values[i];
                firstMode = false;
            }

            i += frequency;
        }

        cout << endl;
    }

    cout << "---------------------------------------------------\n";
}
