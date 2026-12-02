

/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Joandry A. Irizarry Roman
 * Final Project: CoRe Data Analyzer
 * Description: Controls the main program and
 *              handles user menu selections.
 * Due Date: December 2, 2026
 */

#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include "menu.h"
#include "observation.h" // Permite utilizar la estructura Observation
#include "observationOperations.h" // Permite utilizar las funciones de los registros.
#include "fileOperations.h" // Permite usar la funcion que carga el CSV.
#include "statistics.h" // Permite usar las funciones estadisticas.
#include "histogram.h" // Permite utilizar la funcion del histograma.


using namespace std;

int main() {

    // Guarda la opcion que selecciona el usuario.
    int option = 0;
    string input;

    // Define el maximo de registros permitidos.
    const int CAPACITY = 100;

    // Crea 100 espacios inicialmente vacios.
    Observation observations[CAPACITY] = {};

    // Repite el menu hasta seleccionar la opcion 11.
    do {

        // Llama la funcion que muestra el menu.
        displayMenu();

        // Lee la opcion completa del usuario.
        if (!getline(cin, input)) {
            break;
        }

        istringstream stream(input);
        char extra;

        // Verifica que sea un entero entre 1 y 11.
        if (!(stream >> option) || (stream >> extra) ||
            option < 1 || option > 11) {

            cout << "\nInvalid option. Try again.\n";
            continue;
        }

        // Ejecuta la opcion seleccionada.
        switch (option) {

            case 1:
                // Muestra todos los registros ocupados del array.
                displayAllObservations(observations);
                break;

            case 2:
                // Busca un registro por ID y muestra sus datos.
                searchObservation(observations);
                break;

            case 3:
               // Permite agregar un nuevo registro al array.
                addObservation(observations);
                break;

            case 4:
                // Busca un registro por ID y lo elimina.
                deleteObservation(observations);
                break;

            case 5:
                // Busca y muestra los registros del estado seleccionado.
                findObservationsByState(observations);
                break;
            
            case 6:
                // Busca los registros que coinciden con el condado.
                findObservationsByCounty(observations);
                break;

            case 7:
                // Guarda los registros actuales en el archivo CSV.
                saveObservations(observations, CAPACITY);
                break;

            case 8:
                // Carga los registros del CSV al array.
                loadObservations(observations, CAPACITY);
                break;

            
            case 9:
                // Crea el histograma de los porcentajes democratas.
                createHistogram(observations, CAPACITY);
                break;


            case 10:
                 // Calcula promedio, mediana y moda de una columna.
                calculateStatistics(observations, CAPACITY);
                break;

            case 11:
                // Termina el programa.
                cout << "\nThank you for using CoRe Data Analyzer!\n";
                break;

            default:
                // Maneja una opcion incorrecta.
                cout << "\nInvalid option.\n";
                break;
        }

        // Espera Enter antes de regresar al menu.
        if (option != 11) {
            cout << "\n<Press Enter to continue>";
            if (!getline(cin, input)) {
                break;
            }
        }

    } while (option != 11);

    return 0;
}