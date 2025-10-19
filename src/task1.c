#include "task1.h"

#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

float round_two_decimals(float nr) {
    return roundf(nr * ROUND_FACTOR) / ROUND_FACTOR;
}

void calculeaza_medie_generala(secretariat *secretariat) {
    for (int i = 0; i < secretariat->nr_studenti; i++) {
        float suma = 0.0f;
        int nrnote = 0;

        for (int j = 0; j < secretariat->nr_inrolari; j++) {
            if (secretariat->inrolari[j].id_student == secretariat->studenti[i].id) {
                for (int k = 0; k < NUMBER_OF_GRADES; k++) {
                    suma += secretariat->inrolari[j].note[k];
                }
                nrnote++;
            }
        }
        secretariat->studenti[i].medie_generala = nrnote > 0 ?
            round_two_decimals(suma / (float)nrnote) : 0.0f;
    }
}

char *detele_whitespaces(char *str) {
    if (!str) return NULL;
    while (isspace((unsigned char)*str))
        str++;

    if (*str == '\0')
        return str;

    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end))
        end--;

    *(end + 1) = '\0';
    return str;
}

secretariat *citeste_secretariat(const char *nume_fisier) {
    FILE *file = fopen(nume_fisier, "r");
    if (!file) {
        printf("Eroarea la deschiderea fisierului");
        return NULL;
    }

    secretariat *secretariat2 = (secretariat *)malloc(sizeof(secretariat));
    if (!secretariat2) {
        printf("Eroare la alocarea structurii secretariat");
        fclose(file);
        return NULL;
    }

    secretariat2->studenti = NULL;
    secretariat2->nr_studenti = 0;
    secretariat2->materii = NULL;
    secretariat2->nr_materii = 0;
    secretariat2->inrolari = NULL;
    secretariat2->nr_inrolari = 0;

    char line[MAX_LINE_LENGTH];
    char section[MAX_LINE_LENGTH] = {0};

    while (fgets(line, sizeof(line), file)) {
        char *cur_line = strtok(line, "\n");
        cur_line = detele_whitespaces(cur_line);

        if (cur_line[0] == '[' && cur_line[strlen(cur_line) - 1] == ']') {
            strncpy(section, cur_line + 1, strlen(cur_line) - 2);
            section[strlen(cur_line) - 2] = '\0';
            continue;
        }

        if (strcmp(section, "STUDENTI") == 0) {
            secretariat2->studenti = realloc(secretariat2->studenti, (secretariat2->nr_studenti + 1) * sizeof(student));
            if (!secretariat2->studenti) {
                printf("Eroare la realocarea memoriei pentru studenti");
                elibereaza_secretariat(&secretariat2);
                fclose(file);
                return NULL;
            }
            student *student2 = &secretariat2->studenti[secretariat2->nr_studenti];
            memset(student2, 0, sizeof(student));

            char *token = strtok(cur_line, ",");
            if (!token)
                continue;
            student2->id = atoi(detele_whitespaces(token));

            token = strtok(NULL, ",");
            if (!token)
                continue;
            strncpy(student2->nume, detele_whitespaces(token), MAX_STUDENT_NAME - 1);
            student2->nume[MAX_STUDENT_NAME - 1] = '\0';

            token = strtok(NULL, ",");
            if (!token)
                continue;
            student2->an_studiu = atoi(detele_whitespaces(token));

            token = strtok(NULL, ",");
            if (!token)
                continue;
            student2->statut = detele_whitespaces(token)[0];

            student2->medie_generala = 0.0f;
            secretariat2->nr_studenti++;
        } else if (strcmp(section, "MATERII") == 0) {
            secretariat2->materii = realloc(secretariat2->materii, (secretariat2->nr_materii + 1) * sizeof(materie));
            if (!secretariat2->materii) {
                printf("Eroare la realocarea memoriei pentru materii");
                elibereaza_secretariat(&secretariat2);
                fclose(file);
                return NULL;
            }
            materie *materii = &secretariat2->materii[secretariat2->nr_materii];
            materii->nume = NULL;
            materii->nume_titular = NULL;

            char *token = strtok(cur_line, ",");
            if (!token)
                continue;
            materii->id = atoi(detele_whitespaces(token));

            token = strtok(NULL, ",");
            if (!token)
                continue;
            materii->nume = strdup(detele_whitespaces(token));
            if (!materii->nume) {
                printf("Eroare la alocarea numelui materiei");
                elibereaza_secretariat(&secretariat2);
                fclose(file);
                return NULL;
            }

            token = strtok(NULL, ",");
            if (!token)
                continue;
            materii->nume_titular = strdup(detele_whitespaces(token));
            if (!materii->nume_titular) {
                printf("Eroare la alocarea numelui titularului");
                elibereaza_secretariat(&secretariat2);
                fclose(file);
                return NULL;
            }

            secretariat2->nr_materii++;
        } else if (strcmp(section, "INROLARI") == 0) {
            secretariat2->inrolari = realloc(secretariat2->inrolari, (secretariat2->nr_inrolari + 1) *
                    sizeof(inrolare));
            if (!secretariat2->inrolari) {
                printf("Eroare la realocarea memoriei pentru înrolări");
                elibereaza_secretariat(&secretariat2);
                fclose(file);
                return NULL;
            }
            inrolare *inrolari = &secretariat2->inrolari[secretariat2->nr_inrolari];
            memset(inrolari, 0, sizeof(inrolare));

            char *token = strtok(cur_line, ",");
            if (!token)
                continue;
            inrolari->id_student = atoi(detele_whitespaces(token));

            token = strtok(NULL, ",");
            if (!token)
                continue;
            inrolari->id_materie = atoi(detele_whitespaces(token));

            token = strtok(NULL, " ");
            if (!token)
                continue;
            inrolari->note[0] = (float)atof(detele_whitespaces(token));

            token = strtok(NULL, " ");
            if (!token)
                continue;
            inrolari->note[1] = (float)atof(detele_whitespaces(token));

            token = strtok(NULL, " ");
            if (!token)
                continue;
            inrolari->note[2] = (float)atof(detele_whitespaces(token));

            secretariat2->nr_inrolari++;
        }
    }

    fclose(file);
    calculeaza_medie_generala(secretariat2);
    return secretariat2;
}

void adauga_student(secretariat *secretariat, int id, char *nume, int an_studiu, char statut, float medie_generala) {
    secretariat->studenti = realloc(secretariat->studenti, (secretariat->nr_studenti + 1) * sizeof(student));
    if (!secretariat->studenti) {
        perror("Eroare la alocarea memoriei pentru studenti");
        return;
    }

    student *new_student = &secretariat->studenti[secretariat->nr_studenti];
    new_student->id = id;
    strncpy(new_student->nume, nume, MAX_STUDENT_NAME - 1);
    new_student->nume[MAX_STUDENT_NAME - 1] = '\0';
    new_student->an_studiu = an_studiu;
    new_student->statut = statut;
    new_student->medie_generala = medie_generala;

    secretariat->nr_studenti++;
}

void elibereaza_secretariat(secretariat **secretariat) {
    if (!secretariat || !(*secretariat))
        return;

    for (int i = 0; i < (*secretariat)->nr_materii; i++) {
        free((*secretariat)->materii[i].nume);
        free((*secretariat)->materii[i].nume_titular);
    }

    free((*secretariat)->materii);
    free((*secretariat)->studenti);
    free((*secretariat)->inrolari);
    free(*secretariat);
    *secretariat = NULL;
}

