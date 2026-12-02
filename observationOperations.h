
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: observationOperations.h
 * Descripcion: Declara las funciones para mostrar,
 * buscar, agregar y eliminar registros electorales.
 */

#ifndef OBSERVATION_OPERATIONS_H
#define OBSERVATION_OPERATIONS_H

#include "observation.h"

// Busca un registro por ID y devuelve su posicion.
int findObservationById(const Observation data[], int id);

// Busca un espacio vacio dentro del array.
int findEmptySlot(const Observation data[]);

// Muestra todos los registros ocupados.
void displayAllObservations(const Observation data[]);

// Busca y muestra un registro utilizando su ID.
void searchObservation(const Observation data[]);

// Permite agregar una nueva observacion.
void addObservation(Observation data[]);

// Elimina un registro utilizando su ID.
void deleteObservation(Observation data[]);

// OPCION 5: Busca todos los registros de un estado.
void findObservationsByState(const Observation data[]);

// OPCION 6: Busca todos los registros de un condado.
void findObservationsByCounty(const Observation data[]);



#endif
