
/*
 * Proyecto: CoRe Data Analyzer
 * Archivo: observation.h
 * Descripcion: Define la estructura que guarda
 * los datos electorales de cada condado.
 */

#ifndef OBSERVATION_H
#define OBSERVATION_H

#include <string>

// Guarda la informacion de un condado.
struct Observation {

    int id = 0;                 // ID unico del registro
    std::string state;          // Estado
    std::string county;         // Nombre del condado

    int totalVotes = 0;         // Total de votos
    int democraticVotes = 0;    // Votos democratas
    int republicanVotes = 0;    // Votos republicanos

    double democraticShare = 0.0; // Porcentaje democrata

    bool isEmpty = true;        // true = vacio, false = ocupado
};

#endif
