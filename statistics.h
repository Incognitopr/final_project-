
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: statistics.h
 * Descripcion: Declara la funcion que calcula
 * el promedio, la mediana y la moda de los registros.
 */

#ifndef STATISTICS_H
#define STATISTICS_H

#include "observation.h"

// OPCION 10: Calcula las medidas de tendencia central.
// Recibe el array de observaciones y su capacidad.
void calculateStatistics(const Observation data[], int capacity);

#endif
