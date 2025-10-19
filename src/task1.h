#pragma once

#include "../include/structuri.h"

#define ROUND_FACTOR 100.0f
#define MAX_LINE_LENGTH 1000

secretariat *citeste_secretariat(const char *nume_fisier);

void adauga_student(secretariat *secretariat, int id, char *nume, int an_studiu, char statut, float medie_generala);

void elibereaza_secretariat(secretariat **secretariat);

void calculeaza_medie_generala(secretariat *secretariat);

char *detele_whitespaces(char *str);
