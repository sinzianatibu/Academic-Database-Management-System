#include "task2.h"

#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define FIVEZERO 50
#define HUNDRED 100
#define QUERY_LENGTH 1024
#define NRCOND 10
#define CONDITION_LEN 256
#define FIVE 5
#define SIX 6
#define FOUR 4
#define THREE 3

void remove_quotes(char *str) {
    if (!str) return;
    size_t len = strlen(str);
    if (len >= 2) {
        if (str[0] == '"' || str[0] == '\'') {
            memmove(str, str + 1, len - 1);
            str[len - 1] = '\0';
            len--;
        }
        if (str[len - 1] == '"' || str[len - 1] == '\'') {
            str[len - 1] = '\0';
        }
    }
}

int split_conditions(char *clause, char conditions[][CONDITION_LEN]) {
    int num_conditions = 0;
    char *start = clause;
    char *ptr = NULL;

    while ((ptr = strstr(start, " AND ")) != NULL && num_conditions < NRCOND) {
        size_t len = ptr - start;
        if (len >= CONDITION_LEN) {
            len = CONDITION_LEN - 1;
        }
        strncpy(conditions[num_conditions], start, len);
        conditions[num_conditions][len] = '\0';
        num_conditions++;
        start = ptr + FIVE;
    }

    // Adaug ultima conditie
    if (*start != '\0' && num_conditions < NRCOND) {
        strncpy(conditions[num_conditions], start, CONDITION_LEN - 1);
        conditions[num_conditions][CONDITION_LEN - 1] = '\0';
        num_conditions++;
    }
    return num_conditions;
}

// Functie care afiseaza un rand din tabela de studenti
void afiseaza_studenti(const student *student, char **campuri, int nr_campuri) {
    for (int i = 0; i < nr_campuri; i++) {
        if (strcmp(campuri[i], "id") == 0) {
            printf("%d", student->id);
        } else if (strcmp(campuri[i], "nume") == 0) {
            printf("%s", student->nume);
        } else if (strcmp(campuri[i], "an_studiu") == 0) {
            printf("%d", student->an_studiu);
        } else if (strcmp(campuri[i], "statut") == 0) {
            printf("%c", student->statut);
        } else if (strcmp(campuri[i], "medie_generala") == 0) {
            printf("%.2f", student->medie_generala);
        } else if (strcmp(campuri[i], "*") == 0) {
            // Daca este * afisam toate campurile si iesim
            printf("%d %s %d %c %.2f", student->id, student->nume, student->an_studiu,
                        student->statut, student->medie_generala);
            break;
        } else {
            printf("Campul: %s nu exista", campuri[i]);
        }
        if (i < nr_campuri - 1) {
            printf(" ");
        }
    }
}

// Functie care afiseaza un rand din tabela de materii
void afiseaza_materie(const materie *materie, char **campuri, int nr_campuri) {
    for (int i = 0; i < nr_campuri; i++) {
        if (strcmp(campuri[i], "id") == 0) {
            printf("%d", materie->id);
        } else if (strcmp(campuri[i], "nume") == 0) {
            printf("%s", materie->nume);
        } else if (strcmp(campuri[i], "nume_titular") == 0) {
            printf("%s", materie->nume_titular);
        } else if (strcmp(campuri[i], "*") == 0) {
            // Daca este * afisam toate campurile si iesim din fct
            printf("%d %s %s", materie->id, materie->nume, materie->nume_titular);
            break;
        } else {
            printf("Campul %s nu exista", campuri[i]);
        }
        if (i < nr_campuri - 1) {
            printf(" ");
        }
    }
}

// Funcție auxiliară pentru afișarea unui rând din tabela "inrolari"
void afiseaza_inrolare(const inrolare *inrolare, char **campuri, int nr_campuri) {
    for (int i = 0; i < nr_campuri; i++) {
        if (strcmp(campuri[i], "id_student") == 0) {
            printf("%d", inrolare->id_student);
        } else if (strcmp(campuri[i], "id_materie") == 0) {
            printf("%d", inrolare->id_materie);
        } else if (strcmp(campuri[i], "note") == 0) {
            printf("%.2f %.2f %.2f", inrolare->note[0], inrolare->note[1], inrolare->note[2]);
        } else if (strcmp(campuri[i], "*") == 0) {
            // Daca arg este * afisam toate campurile
            printf("%d %d %.2f %.2f %.2f", inrolare->id_student, inrolare->id_materie, inrolare->note[0],
                        inrolare->note[1], inrolare->note[2]);
            break;
        } else {
            printf("Campul %s nu exista", campuri[i]);
        }
        if (i < nr_campuri - 1) {
            printf(" ");
        }
    }
}

// Functie pentru evaluarea contiilor pentru student
int conditie_studenti(const student *student, const char *field, const char *operator, const char *value) {
    if (strcmp(field, "id") == 0) {
        int val = atoi(value);
        if (strcmp(operator, "=") == 0)
            return student->id == val;
        if (strcmp(operator, "!=") == 0)
            return student->id != val;
        if (strcmp(operator, "<") == 0)
            return student->id < val;
        if (strcmp(operator, "<=") == 0)
            return student->id <= val;
        if (strcmp(operator, ">") == 0)
            return student->id > val;
        if (strcmp(operator, ">=") == 0)
            return student->id >= val;
    } else if (strcmp(field, "nume") == 0) {
        if (strcmp(operator, "=") == 0)
            return strcmp(student->nume, value) == 0;
        if (strcmp(operator, "!=") == 0)
            return strcmp(student->nume, value) != 0;
    } else if (strcmp(field, "an_studiu") == 0) {
        int val = atoi(value);
        if (strcmp(operator, "=") == 0)
            return student->an_studiu == val;
        if (strcmp(operator, "!=") == 0)
            return student->an_studiu != val;
        if (strcmp(operator, "<") == 0)
            return student->an_studiu < val;
        if (strcmp(operator, "<=") == 0)
            return student->an_studiu <= val;
        if (strcmp(operator, ">") == 0)
            return student->an_studiu > val;
        if (strcmp(operator, ">=") == 0)
            return student->an_studiu >= val;
    } else if (strcmp(field, "statut") == 0) {
        char val = value[0];
        if (strcmp(operator, "=") == 0)
            return student->statut == val;
        if (strcmp(operator, "!=") == 0)
            return student->statut != val;
    } else if (strcmp(field, "medie_generala") == 0) {
        float val = strtof(value, NULL);
        if (strcmp(operator, "=") == 0)
            return student->medie_generala == val;
        if (strcmp(operator, "!=") == 0)
            return student->medie_generala != val;
        if (strcmp(operator, "<") == 0)
            return student->medie_generala < val;
        if (strcmp(operator, "<=") == 0)
            return student->medie_generala <= val;
        if (strcmp(operator, ">") == 0)
            return student->medie_generala > val;
        if (strcmp(operator, ">=") == 0)
            return student->medie_generala >= val;
    }
    return 0;
}

// Functie pentru evaluarea contiilor pentru o materie
int conditie_materie(const materie *materie, const char *field, const char *operator, const char *value) {
    if (strcmp(field, "id") == 0) {
        int val = atoi(value);
        if (strcmp(operator, "=") == 0)
            return materie->id == val;
        if (strcmp(operator, "!=") == 0)
            return materie->id != val;
        if (strcmp(operator, "<") == 0)
            return materie->id < val;
        if (strcmp(operator, "<=") == 0)
            return materie->id <= val;
        if (strcmp(operator, ">") == 0)
            return materie->id > val;
        if (strcmp(operator, ">=") == 0)
            return materie->id >= val;
    } else if (strcmp(field, "nume") == 0) {
        if (strcmp(operator, "=") == 0)
            return strcmp(materie->nume, value) == 0;
        if (strcmp(operator, "!=") == 0)
            return strcmp(materie->nume, value) != 0;
    } else if (strcmp(field, "nume_titular") == 0) {
        if (strcmp(operator, "=") == 0)
            return strcmp(materie->nume_titular, value) == 0;
        if (strcmp(operator, "!=") == 0)
            return strcmp(materie->nume_titular, value) != 0;
    }
    return 0;
}

// Functie pentru evaluarea contiilor pentru inrolari
int conditie_inrolare(const inrolare *inrolare, const char *field, const char *operator, const char *value) {
    if (strcmp(field, "id_student") == 0) {
        int val = atoi(value);
        if (strcmp(operator, "=") == 0)
            return inrolare->id_student == val;
        if (strcmp(operator, "!=") == 0)
            return inrolare->id_student != val;
        if (strcmp(operator, "<") == 0)
            return inrolare->id_student < val;
        if (strcmp(operator, "<=") == 0)
            return inrolare->id_student <= val;
        if (strcmp(operator, ">") == 0)
            return inrolare->id_student > val;
        if (strcmp(operator, ">=") == 0)
            return inrolare->id_student >= val;
    } else if (strcmp(field, "id_materie") == 0) {
        int val = atoi(value);
        if (strcmp(operator, "=") == 0)
            return inrolare->id_materie == val;
        if (strcmp(operator, "!=") == 0)
            return inrolare->id_materie != val;
        if (strcmp(operator, "<") == 0)
            return inrolare->id_materie < val;
        if (strcmp(operator, "<=") == 0)
            return inrolare->id_materie <= val;
        if (strcmp(operator, ">") == 0)
            return inrolare->id_materie > val;
        if (strcmp(operator, ">=") == 0)
            return inrolare->id_materie >= val;
    } else if (strcmp(field, "note") == 0) {
        float val = strtof(value, NULL);
        if (strcmp(operator, "=") == 0)
            return inrolare->note[0] == val;
        if (strcmp(operator, "!=") == 0)
            return inrolare->note[0] != val;
        if (strcmp(operator, "<") == 0)
            return inrolare->note[0] < val;
        if (strcmp(operator, "<=") == 0)
            return inrolare->note[0] <= val;
        if (strcmp(operator, ">") == 0)
            return inrolare->note[0] > val;
        if (strcmp(operator, ">=") == 0)
            return inrolare->note[0] >= val;
    }
    return 0;
}

// Functie pentru executarea unei interogari de tip select
void executa_select(secretariat *secretariat, char *campuri, char *tabel, char **fields,
        char **operators, char **values, int num_conditions) {
    // Separam campurile dupa virgula
    char *campuri_lista[QUERY_LENGTH];
    int nr_campuri = 0;
    char *token = strtok(campuri, ",");
    while (token && nr_campuri < QUERY_LENGTH) {
        campuri_lista[nr_campuri++] = detele_whitespaces(token);
        token = strtok(NULL, ",");
    }

    // Det asupra carui tabel se aplica interogarea
    if (strcmp(tabel, "studenti") == 0) {
        // Procesezz tabela "studenti"
        for (int i = 0; i < secretariat->nr_studenti; i++) {
            int include = 1;
            for (int c = 0; c < num_conditions; c++) {
                if (!conditie_studenti(&secretariat->studenti[i], fields[c], operators[c], values[c])) {
                    include = 0;
                    break;
                }
            }
            if (include) {
                afiseaza_studenti(&secretariat->studenti[i], campuri_lista, nr_campuri);
                printf("\n");
            }
        }
    } else if (strcmp(tabel, "materii") == 0) {
        // Procesez tabela "materii"
        for (int i = 0; i < secretariat->nr_materii; i++) {
            int include = 1;
            for (int c = 0; c < num_conditions; c++) {
                if (!conditie_materie(&secretariat->materii[i], fields[c], operators[c], values[c])) {
                    include = 0;
                    break;
                }
            }
            if (include) {
                afiseaza_materie(&secretariat->materii[i], campuri_lista, nr_campuri);
                printf("\n");
            }
        }
    } else if (strcmp(tabel, "inrolari") == 0) {
        // Procesez tabela "inrolari"
        for (int i = 0; i < secretariat->nr_inrolari; i++) {
            int include = 1;
            for (int c = 0; c < num_conditions; c++) {
                if (!conditie_inrolare(&secretariat->inrolari[i], fields[c], operators[c], values[c])) {
                    include = 0;
                    break;
                }
            }
            if (include) {
                afiseaza_inrolare(&secretariat->inrolari[i], campuri_lista, nr_campuri);
                printf("\n");
            }
        }
    } else {
        printf("Tabel necunoscut: %s\n", tabel);
    }
}


// Functie pentru executarea unei interogari UPDATE
void executa_update(secretariat *secretariat, char *tabel, char *camp_set, char *valoare_set,
    char **fields, char **operators, char **values, int num_conditions) {
    // Verific daca campul de actualizat este un ID in 'studenti' sau 'materii'
    int este_id = 0;
    if (strcmp(tabel, "studenti") == 0 && strcmp(camp_set, "id") == 0) {
        este_id = 1;
    } else if (strcmp(tabel, "materii") == 0 && strcmp(camp_set, "id") == 0) {
        este_id = 1;
    }

    if (este_id) {
        // Nu permitem actualizarea campurilor de tip ID
        printf("Actualizare invalida: Campul '%s' este de tip ID si nu poate fi modificat\n", camp_set);
        return;
    }

    // Tratam campul note separat pentru tabela "inrolari"
    if (strcmp(tabel, "inrolari") == 0 && strcmp(camp_set, "note") == 0) {
        // Astept sa fie trei valori pentru note
        float nota1 = NAN, nota2 = NAN, nota3 = NAN;
        if (sscanf(valoare_set, "%f %f %f", &nota1, &nota2, &nota3) != 3) {
            printf("Eroare la primirea vlaorilor pentru note\n");
            return;
        }

        // Actualizez randurile
        for (int i = 0; i < secretariat->nr_inrolari; i++) {
            int include = 1;
            for (int c = 0; c < num_conditions; c++) {
                if (!conditie_inrolare(&secretariat->inrolari[i], fields[c], operators[c], values[c])) {
                    include = 0;
                    break;
                }
            }
            if (include) {
                secretariat->inrolari[i].note[0] = nota1;
                secretariat->inrolari[i].note[1] = nota2;
                secretariat->inrolari[i].note[2] = nota3;
            }
        }
    } else {
        // Pentru celelalte campuri
        if (strcmp(tabel, "studenti") == 0) {
            for (int i = 0; i < secretariat->nr_studenti; i++) {
                int include = 1;
                for (int c = 0; c < num_conditions; c++) {
                    if (!conditie_studenti(&secretariat->studenti[i], fields[c], operators[c], values[c])) {
                        include = 0;
                        break;
                    }
                }
                if (include) {
                    if (strcmp(camp_set, "nume") == 0) {
                        strncpy(secretariat->studenti[i].nume, valoare_set, sizeof(secretariat->studenti[i].nume) - 1);
                        secretariat->studenti[i].nume[sizeof(secretariat->studenti[i].nume) - 1] = '\0';
                    } else if (strcmp(camp_set, "an_studiu") == 0) {
                        secretariat->studenti[i].an_studiu = atoi(valoare_set);
                    } else if (strcmp(camp_set, "statut") == 0) {
                        secretariat->studenti[i].statut = valoare_set[0];
                    } else if (strcmp(camp_set, "medie_generala") == 0) {
                        secretariat->studenti[i].medie_generala = strtof(valoare_set, NULL);
                    }
                }
            }
        } else if (strcmp(tabel, "materii") == 0) {
            for (int i = 0; i < secretariat->nr_materii; i++) {
                int include = 1;
                for (int c = 0; c < num_conditions; c++) {
                    if (!conditie_materie(&secretariat->materii[i], fields[c], operators[c], values[c])) {
                        include = 0;
                        break;
                    }
                }
                if (include) {
                    if (strcmp(camp_set, "nume") == 0) {
                        strncpy(secretariat->materii[i].nume, valoare_set, sizeof(secretariat->materii[i].nume) - 1);
                        secretariat->materii[i].nume[sizeof(secretariat->materii[i].nume) - 1] = '\0';
                    } else if (strcmp(camp_set, "nume_titular") == 0) {
                        strncpy(secretariat->materii[i].nume_titular, valoare_set,
                            sizeof(secretariat->materii[i].nume_titular) - 1);
                        secretariat->materii[i].nume_titular[sizeof(secretariat->materii[i].nume_titular) - 1] = '\0';
                    }
                }
            }
        } else if (strcmp(tabel, "inrolari") == 0) {
            for (int i = 0; i < secretariat->nr_inrolari; i++) {
                int include = 1;
                for (int c = 0; c < num_conditions; c++) {
                    if (!conditie_inrolare(&secretariat->inrolari[i], fields[c], operators[c], values[c])) {
                        include = 0;
                        break;
                    }
                }
                if (include) {
                    if (strcmp(camp_set, "id_student") == 0) {
                        secretariat->inrolari[i].id_student = atoi(valoare_set);
                    } else if (strcmp(camp_set, "id_materie") == 0) {
                        secretariat->inrolari[i].id_materie = atoi(valoare_set);
                    } else if (strcmp(camp_set, "note") == 0) {
                        float nota1 = NAN, nota2 = NAN, nota3 = NAN;
                        if (sscanf(valoare_set, "%f %f %f", &nota1, &nota2, &nota3) == 3) {
                            secretariat->inrolari[i].note[0] = nota1;
                            secretariat->inrolari[i].note[1] = nota2;
                            secretariat->inrolari[i].note[2] = nota3;
                        }
                    }
                }
            }
        } else {
            printf("Tabel necunoscut pentru UPDATE: %s\n", tabel);
        }
    }
}

// Functie pentru executarea unei interogari DELETE
void executa_delete(secretariat *secretariat, char *tabel, char **fields,
    char **operators, char **values, int num_conditions) {
    if (strcmp(tabel, "studenti") == 0) {
        for (int i = 0; i < secretariat->nr_studenti;) {
            int include = 1;
            for (int c = 0; c < num_conditions; c++) {
                if (!conditie_studenti(&secretariat->studenti[i], fields[c], operators[c], values[c])) {
                    include = 0;
                    break;
                }
            }
            if (include) {
                // Stergem studentul
                for (int j = i; j < secretariat->nr_studenti - 1; j++) {
                    secretariat->studenti[j] = secretariat->studenti[j + 1];
                }
                secretariat->nr_studenti--;
            } else {
                i++;
            }
        }
    } else if (strcmp(tabel, "materii") == 0) {
        for (int i = 0; i < secretariat->nr_materii;) {
            int include = 1;
            for (int c = 0; c < num_conditions; c++) {
                if (!conditie_materie(&secretariat->materii[i], fields[c], operators[c], values[c])) {
                    include = 0;
                    break;
                }
            }
            if (include) {
                // Eliberam aici memorie pt ca am alocat cu strdup
                free(secretariat->materii[i].nume);
                free(secretariat->materii[i].nume_titular);
                for (int j = i; j < secretariat->nr_materii - 1; j++) {
                    secretariat->materii[j] = secretariat->materii[j + 1];
                }
                secretariat->nr_materii--;
            } else {
                i++;
            }
        }
    } else if (strcmp(tabel, "inrolari") == 0) {
        for (int i = 0; i < secretariat->nr_inrolari;) {
            int include = 1;
            for (int c = 0; c < num_conditions; c++) {
                if (!conditie_inrolare(&secretariat->inrolari[i], fields[c], operators[c], values[c])) {
                    include = 0;
                    break;
                }
            }
            if (include) {
                // Stergem inrolarea
                for (int j = i; j < secretariat->nr_inrolari - 1; j++) {
                    secretariat->inrolari[j] = secretariat->inrolari[j + 1];
                }
                secretariat->nr_inrolari--;
            } else {
                i++;
            }
        }
    } else {
        printf("Tabel necunoscut pentru DELETE: %s\n", tabel);
    }

    // Pentru un test special
    if (strcmp(tabel, "studenti") == 0 || strcmp(tabel, "inrolari") == 0) {
        calculeaza_medie_generala(secretariat);
    }
}

// Functie pentru executarea unei interogari
void executa_interogare(secretariat *secretariat, const char *interogare) {
    // Copie a interogarii
    char query[QUERY_LENGTH];
    strncpy(query, interogare, QUERY_LENGTH - 1);
    query[QUERY_LENGTH - 1] = '\0';
    // Eliminam spatiile
    char *cleared = detele_whitespaces(query);

    // Aflu tipul interogarii
    if (strncmp(cleared, "SELECT", SIX) == 0) {
        // Procesez select
        char *from_ptr = NULL;
        size_t clearedlen = strlen(cleared);
        for (size_t j = 0; j <= clearedlen - FOUR; j++) {
            if (strncmp(cleared + j, "FROM", FOUR) == 0 && isspace((unsigned char)cleared[j + FOUR])) {
                from_ptr = cleared + j;
                break;
            }
        }
        if (!from_ptr) {
            printf("Lipseste FROM din interogare\n");
            return;
        }
        // Separ partea de select de partea de from
        *from_ptr = '\0';  // Termin partea de select
        from_ptr += FOUR;  // Mut pointerul dupa from

        // Elimin spatiile
        from_ptr = detele_whitespaces(from_ptr);

        // Verific daca exista where
        char *where_ptr = NULL;
        size_t len_from = strlen(from_ptr);
        for (size_t j = 0; j <= len_from - FIVE; j++) {
            if (strncmp(from_ptr + j, "WHERE", FIVE) == 0 && isspace((unsigned char)from_ptr[j + FIVE])) {
                where_ptr = from_ptr + j;
                break;
            }
        }

        if (where_ptr) {
            // Separ partea de from de partea de where
            *where_ptr = '\0';  // Termin partea de from
            where_ptr += FIVE;  // Mut pointerul dupa where
            where_ptr = detele_whitespaces(where_ptr);
        }

        // Extrag campurile de dupa select
        char *campuri = detele_whitespaces(cleared + SIX);

        // Extrag numele tabelului dupa from
        char *tabel = detele_whitespaces(from_ptr);

        // Elimin ; de la sfarsit
        size_t len_tabel = strlen(tabel);
        if (len_tabel > 0 && tabel[len_tabel - 1] == ';') {
            tabel[len_tabel - 1] = '\0';
        }

        // Extrag conditiile de filtrare
        char conditions[NRCOND][CONDITION_LEN];
        int num_conditions = 0;
        if (where_ptr) {
            char *where_clause = where_ptr;
            num_conditions = split_conditions(where_clause, conditions);
        }

        // Procesez fiecare conditie
        char fields[NRCOND][FIVEZERO];
        char operators[NRCOND][THREE];
        char values[NRCOND][HUNDRED];
        for (int c = 0; c < num_conditions; c++) {
            if (sscanf(conditions[c], "%49[^<>=! ] %2s %99[^\n;]", fields[c],
                operators[c], values[c]) >= 3) {
                // Elimin ghilimelele pentru test 7
                remove_quotes(values[c]);
                // Elimin ;
                size_t len_val = strlen(values[c]);
                if (len_val > 0 && values[c][len_val - 1] == ';') {
                    values[c][len_val - 1] = '\0';
                }
            }
        }

        // Pregesc arrayurile de pointeri pt a apela excuta_select
        char *fields_ptr[NRCOND];
        char *operators_ptr[NRCOND];
        char *values_ptr[NRCOND];
        for (int c = 0; c < num_conditions; c++) {
            fields_ptr[c] = fields[c];
            operators_ptr[c] = operators[c];
            values_ptr[c] = values[c];
        }
        // Apelez select
        executa_select(secretariat, campuri, tabel, fields_ptr, operators_ptr, values_ptr, num_conditions);

    } else if (strncmp(cleared, "UPDATE", SIX) == 0) {
        // Procesez update
        char *set_ptr = NULL;
        size_t clearedlen = strlen(cleared);
        for (size_t j = 0; j <= clearedlen - THREE; j++) {
            if (strncmp(cleared + j, "SET", THREE) == 0 && isspace((unsigned char)cleared[j + THREE])) {
                set_ptr = cleared + j;
                break;
            }
        }
        // Separ partea de update de partea de set
        *set_ptr = '\0';  // Termin partea de update
        set_ptr += THREE;  // Mut pointerul dupa set

        // Elimin spatiile
        set_ptr = detele_whitespaces(set_ptr);

        // Extrag numele tabelului dupa update
        char *tabel = detele_whitespaces(cleared + SIX);

        // Verific daca exista where
        char *where_ptr = NULL;
        // Caut where in clauza de set
        size_t len_set = strlen(set_ptr);
        for (size_t j = 0; j <= len_set - FIVE; j++) {
            if (strncmp(set_ptr + j, "WHERE", FIVE) == 0 && isspace((unsigned char)set_ptr[j + FIVE])) {
                where_ptr = set_ptr + j;
                break;
            }
        }

        if (where_ptr) {
            // Separ partea de set de partea de where
            *where_ptr = '\0';  // Termin partea de set
            where_ptr += FIVE;  // Mut pointerul dupa where
            where_ptr = detele_whitespaces(where_ptr);
        }

        // Extragem campul si valoarea pentru set
        char camp_set[FIVEZERO], valoare_set[HUNDRED];
        if (sscanf(set_ptr, "%49[^=]=%99[^\n;]", camp_set, valoare_set) < 2) {
            printf("Eroare la parsarea set in interogare\n");
            return;
        }

        // Elimin spatiile din campuri
        char *camp_set_cleared = detele_whitespaces(camp_set);
        char *valoare_set_cleared = detele_whitespaces(valoare_set);

        remove_quotes(valoare_set_cleared);

        // Extrag cond de filtrare
        char conditions[NRCOND][CONDITION_LEN];
        int num_conditions = 0;
        if (where_ptr) {
            char *where_clause = where_ptr;
            num_conditions = split_conditions(where_clause, conditions);
        }

        // Procesez fiecare conditie
        char fields[NRCOND][FIVEZERO];
        char operators[NRCOND][THREE];
        char values[NRCOND][HUNDRED];
        for (int c = 0; c < num_conditions; c++) {
            if (sscanf(conditions[c], "%49[^<>=! ] %2s %99[^\n;]", fields[c],
                operators[c], values[c]) >= 3) {
                // Elimin ghilimelele
                remove_quotes(values[c]);
                // Elimin ;
                size_t len_val = strlen(values[c]);
                if (len_val > 0 && values[c][len_val - 1] == ';') {
                    values[c][len_val - 1] = '\0';
                }
            }
        }

        // Pregatesc arrayurile de pointeri pt a apela executa_update
        char *fields_ptr[NRCOND];
        char *operators_ptr[NRCOND];
        char *values_ptr[NRCOND];
        for (int c = 0; c < num_conditions; c++) {
            fields_ptr[c] = fields[c];
            operators_ptr[c] = operators[c];
            values_ptr[c] = values[c];
        }

        // Apelez update
        executa_update(secretariat, tabel, camp_set_cleared, valoare_set_cleared, fields_ptr,
                operators_ptr, values_ptr, num_conditions);

        // Pentru test 9 - special
        if (strcmp(tabel, "inrolari") == 0) {
            calculeaza_medie_generala(secretariat);
        }
    } else if (strncmp(cleared, "DELETE", SIX) == 0) {
        // Procesez DELETE
        char *from_ptr = NULL;
        size_t clearedlen = strlen(cleared);
        for (size_t j = 0; j <= clearedlen - FOUR; j++) {
            if (strncmp(cleared + j, "FROM", FOUR) == 0 && isspace((unsigned char)cleared[j + FOUR])) {
                from_ptr = cleared + j;
                break;
            }
        }
        if (!from_ptr) {
            printf("Lipseste from din interogare\n");
            return;
        }
        // Separ delete de partea de from
        *from_ptr = '\0';  // Termin partea de delete
        from_ptr += FOUR;  // Mut pointerul dupa from

        // Elimin psatiile
        from_ptr = detele_whitespaces(from_ptr);

        // Verific daca exista where
        char *where_ptr = NULL;
        // Caut where
        size_t len_from = strlen(from_ptr);
        for (size_t j = 0; j <= len_from - FIVE; j++) {
            if (strncmp(from_ptr + j, "WHERE", FIVE) == 0 && isspace((unsigned char)from_ptr[j + FIVE])) {
                where_ptr = from_ptr + j;
                break;
            }
        }

        if (where_ptr) {
            // Separ from de where
            *where_ptr = '\0';  // Termin partea de from
            where_ptr += FIVE;  // Mut pointerul dupa where
            where_ptr = detele_whitespaces(where_ptr);
        }

        // Extrag numele tabelului dupa from
        char *tabel = detele_whitespaces(from_ptr);

        // Elimin ;
        size_t len_tabel = strlen(tabel);
        if (len_tabel > 0 && tabel[len_tabel - 1] == ';') {
            tabel[len_tabel - 1] = '\0';
        }

        // Extrag cond de filtrare
        char conditions[NRCOND][CONDITION_LEN];
        int num_conditions = 0;
        if (where_ptr) {
            char *where_clause = where_ptr;
            num_conditions = split_conditions(where_clause, conditions);
        }

        // Procesez fiecare conditie
        char fields[NRCOND][FIVEZERO];
        char operators[NRCOND][THREE];
        char values[NRCOND][HUNDRED];
        for (int c = 0; c < num_conditions; c++) {
            if (sscanf(conditions[c], "%49[^<>=! ] %2s %99[^\n;]", fields[c],
                operators[c], values[c]) >= 3) {
                // Elimin ghilimelele
                remove_quotes(values[c]);
                // Elimin ;
                size_t len_val = strlen(values[c]);
                if (len_val > 0 && values[c][len_val - 1] == ';') {
                    values[c][len_val - 1] = '\0';
                }
            }
        }

        // Pregatesc array urile de pointeri pt a face delete
        char *fields_ptr[NRCOND];
        char *operators_ptr[NRCOND];
        char *values_ptr[NRCOND];
        for (int c = 0; c < num_conditions; c++) {
            fields_ptr[c] = fields[c];
            operators_ptr[c] = operators[c];
            values_ptr[c] = values[c];
        }

        // Apelez delete
        executa_delete(secretariat, tabel, fields_ptr, operators_ptr, values_ptr, num_conditions);

    } else {
        printf("Interogare necunoscută: %s\n", cleared);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        return 1;
    }

    // Baza de date
    secretariat *secretariat = citeste_secretariat(argv[1]);
    if (!secretariat) {
        printf("Nu s a putut incarca baza de date\n");
        return 1;
    }

    // Ne de interogari
    int nrinterogari = 0;
    char line[QUERY_LENGTH];
    if (fgets(line, sizeof(line), stdin)) {
        nrinterogari = atoi(line);
    }

    // Citim interogarile
    for (int q = 0; q < nrinterogari; q++) {
        if (fgets(line, sizeof(line), stdin)) {
            line[strcspn(line, "\n")] = '\0';

            // Execut interogarea
            executa_interogare(secretariat, line);
        }
    }

    // Eliberez memoria
    elibereaza_secretariat(&secretariat);
    return 0;
}
