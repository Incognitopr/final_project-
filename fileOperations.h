
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: fileOperations.h
 * Descripcion: Declara las funciones para
 * cargar los registros desde un archivo CSV.
 */

#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "observation.h"

// Carga los registros del CSV al array.
// Devuelve true si la carga fue exitosa.
bool loadObservations(Observation data[], int capacity);

// OPCION 7: Guarda los registros ocupados en el archivo CSV.
// Devuelve true si logra guardar y false si ocurre un error.
bool saveObservations(const Observation data[], int capacity);

#endif
