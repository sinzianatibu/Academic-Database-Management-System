#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "task1.h"
#include "../include/structuri.h"

// Funcție pentru a executa o interogare SELECT simplă
void executa_interogare(secretariat *sec, const char *interogare);

// Funcții auxiliare
void afiseaza_studenti(const student *student, char **campuri, int nr_campuri);
void afiseaza_materie(const materie *materie, char **campuri, int nr_campuri);
void afiseaza_inrolare(const inrolare *inrolare, char **campuri, int nr_campuri);
