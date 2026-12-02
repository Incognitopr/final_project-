
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: histogram.cpp
 * Descripcion: Cuenta los porcentajes democratas
 * y muestra un histograma vertical de 10 grupos.
 */

#include <iostream>
#include <iomanip>
#include <string>
#include "histogram.h"

using namespace std;

// OPCION 9: Crea el histograma de Democratic Share.
void createHistogram(const Observation data[], int capacity) {

    cout << "\nHISTOGRAM OPTION\n";
    cout << "---------------------------------------------------\n";
    cout << "Column name: DEM SHARE\n";
    cout << "---------------------------------------------------\n";

    // Define los 10 grupos del histograma.
    const int BINS = 10;

    // Guarda la cantidad de registros de cada grupo.
    int frequencies[BINS] = {};

    // Cuenta los registros ocupados.
    int count = 0;

    // Recorre todas las observaciones del array.
    for (int i = 0; i < capacity; i++) {

        // Ignora los espacios vacios.
        if (data[i].isEmpty) {
            continue;
        }

        // Obtiene el porcentaje del registro.
        double share = data[i].democraticShare;

        // Determina a que grupo pertenece el porcentaje.
        int bin = static_cast<int>(share / 10);

        // El porcentaje 100 pertenece al ultimo grupo.
        if (bin == 10) {
            bin = 9;
        }

        // Aumenta la frecuencia del grupo seleccionado.
        frequencies[bin]++;

        // Cuenta la observacion utilizada.
        count++;
    }

    // Verifica si no hay registros para mostrar.
    if (count == 0) {
        cout << "\nThe Data Frame is empty!\n";
        return;
    }

    // Busca la frecuencia mas alta.
    int maxFrequency = 0;

    for (int i = 0; i < BINS; i++) {
        if (frequencies[i] > maxFrequency) {
            maxFrequency = frequencies[i];
        }
    }

    cout << "\nObservation count\n\n";

    // Dibuja el histograma desde arriba hacia abajo.
    for (int level = maxFrequency; level >= 1; level--) {

        cout << setw(3) << level << " |";

        // Recorre los 10 grupos en cada nivel.
        for (int i = 0; i < BINS; i++) {

            // Dibuja un asterisco si el grupo llega al nivel.
            if (frequencies[i] >= level) {
                cout << setw(8) << "*";
            }
            else {
                cout << setw(8) << " ";
            }
        }

        cout << endl;
    }

    // Dibuja la linea horizontal del histograma.
    cout << "  0 +";
    cout << string(BINS * 8, '-') << endl;

    // Muestra los intervalos de los porcentajes.
    for (int i = 0; i < BINS; i++) {
        cout << setw(8)
             << to_string(i * 10) + "-" +
                to_string((i + 1) * 10);
    }

    cout << "\n     Democratic share (%)\n";

    // Muestra la cantidad total de registros utilizados.
    cout << "\nObservations analyzed: " << count << endl;
}
