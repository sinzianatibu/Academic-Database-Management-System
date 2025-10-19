#include "task3.h"

#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define Number_of_blocks 4
#define MAX_PADDING 3

void xor_bytes(const unsigned char *a, const unsigned char *b, size_t len, unsigned char *out) {
    for (size_t i = 0; i < len; i++) {
        out[i] = a[i] ^ b[i];
    }
}

void apply_s_box(unsigned char *block, const unsigned char *key, size_t key_len) {
    for (size_t i = 0; i < Number_of_blocks; i++) {
        block[i] ^= key[i % key_len];
    }
}

void apply_p_box(unsigned char *block, size_t block_size) {
    unsigned char temp[block_size];
    for (size_t i = 0; i < block_size; i++) {
        temp[(i * (block_size - 1) + 2) % block_size] = block[i];
    }
    memcpy(block, temp, block_size);
}

unsigned char* pad(const unsigned char *data, size_t data_len, size_t *padded_len) {
    size_t remainder = data_len % Number_of_blocks;
    if (remainder == 0) {
        *padded_len = data_len;
    } else {
        *padded_len = data_len + (Number_of_blocks - remainder);
    }

    unsigned char *padded_data = calloc(*padded_len, sizeof(unsigned char));
    if (!padded_data) {
        fprintf(stderr, "Eroare la alocarea memoriei pentru padding\n");
        exit(EXIT_FAILURE);
    }

    memcpy(padded_data, data, data_len);

    return padded_data;
}

void cripteaza_studenti(secretariat *secretariat, void *key, size_t key_len,
                        void *iv, size_t iv_len, char *cale_output) {
    if (!secretariat || !key || !iv || !cale_output) {
        fprintf(stderr, "Argumente invalide pentru cripteaza_studenti\n");
        return;
    }

    size_t studenti_size = secretariat->nr_studenti * sizeof(student);
    unsigned char *studenti_data = (unsigned char *)secretariat->studenti;

    size_t padded_size = 0;
    unsigned char *padded_data = pad(studenti_data, studenti_size, &padded_size);

    FILE *outfile = fopen(cale_output, "wb");
    if (!outfile) {
        fprintf(stderr, "Eroare la deschiderea fisierului de iesire: %s\n", cale_output);
        free(padded_data);
        return;
    }

    size_t BLOCK_SIZE = padded_size / Number_of_blocks;
    unsigned char *encrypted_data = malloc(padded_size);
    if (!encrypted_data) {
        fprintf(stderr, "Eroare la alocarea memoriei pentru datele criptate\n");
        fclose(outfile);
        free(padded_data);
        return;
    }

    unsigned char prev_encrypted[BLOCK_SIZE];
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        prev_encrypted[i] = ((unsigned char *)iv)[i % iv_len];
    }

    for (size_t b = 0; b < Number_of_blocks; b++) {
        unsigned char current_block[BLOCK_SIZE];
        memcpy(current_block, padded_data + b * BLOCK_SIZE, BLOCK_SIZE);

        unsigned char xored_block[BLOCK_SIZE];
        xor_bytes(current_block, prev_encrypted, BLOCK_SIZE, xored_block);

        apply_s_box(xored_block, (unsigned char*)key, key_len);

        apply_p_box(xored_block, BLOCK_SIZE);

        memcpy(encrypted_data + b * BLOCK_SIZE, xored_block, BLOCK_SIZE);

        memcpy(prev_encrypted, xored_block, BLOCK_SIZE);
    }

    size_t written = fwrite(encrypted_data, sizeof(unsigned char), padded_size, outfile);
    if (written != padded_size) {
        fprintf(stderr, "Eroare la scrierea datelor criptate in fisier\n");
    }

    fclose(outfile);
    free(padded_data);
    free(encrypted_data);
}
