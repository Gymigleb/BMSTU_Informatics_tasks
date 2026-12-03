#include <stdio.h>

#include <string.h>

#include <stdlib.h>

#include <stdbool.h>

 

typedef struct {

    char surname[9];

    char gender[9];

    int suit_size;

    int shoe_size;

    int hat_size;

} person;

 

int main() {

    int M41=0, M42=0, M43=0, W35=0, W36=0, w1=0, m1=0, w2=0, m2=0;

    person P[8] = {

        {"Johnson", "Woman", 53, 42, 56},

        {"Campbell", "Man", 52, 35, 52},

        {"Campbell", "Woman", 52, 35, 52},

        {"Johnson", "Man", 53, 42, 56},

        {"Adams", "Woman", 48, 37, 50},

        {"Baker", "Man", 56, 45, 62},

        {"Smith", "Man", 51, 43, 58},

        {"Florence", "Woman", 50, 39, 54}

    };

    person W[8];

    person M[8];

    printf("1 - surname\n");

    printf("2 - gender\n");

    printf("3 - suit size\n");

    printf("4 - shoe size\n");

    printf("5 - hat size\n");

    printf("\n");

    printf("\n");

    printf("1          |2           |3      |4      |5\n");

 

    for (int i = 0; i < 8; i++) {

        printf("%-10s | %-10s | %-5d | %-5d | %-5d\n", P[i].surname, P[i].gender, P[i].suit_size, P[i].shoe_size, P[i].hat_size);

        if (P[i].shoe_size==41 && strcmp(P[i].gender,"Man")==0) {M41++;}

        if (P[i].shoe_size==42 && strcmp(P[i].gender,"Man")==0) {M42++;}

        if (P[i].shoe_size==43 && strcmp(P[i].gender,"Man")==0) {M43++;}

        if (P[i].shoe_size==35 && strcmp(P[i].gender,"Woman")==0) {W35++;}

        if (P[i].shoe_size==36 && strcmp(P[i].gender,"Woman")==0) {W36++;}

    }

    printf("\n");

    printf("\n");

    printf("M41 %d\n",M41);

    printf("M42 %d\n",M42);

    printf("M43 %d\n",M43);

    printf("W35 %d\n",W35);

    printf("W36 %d\n",W36);

    printf("\n");

    printf("\n");

 

    for (int i = 0; i < 8; i++) {

        if (strcmp(P[i].gender,"Woman")==0) {

            W[w1] = P[i];

            w1++;

            w2++;

        }

        if (strcmp(P[i].gender,"Man")==0) {

            M[m1] = P[i];

            m1++;

            m2++;

        }

    }

    printf("Woman \n");

    printf("1          |2           |3      |4      |5\n");

    for (int i = 0; i < w1; i++) {

        printf("%-10s | %-10s | %-5d | %-5d | %-5d\n", W[i].surname, W[i].gender, W[i].suit_size, W[i].shoe_size, W[i].hat_size);

    }

    for (int i = 0; i < w1 - 1; i++) {

        for (int j = 0; j < w1 - 1 - i; j++) {

            if (strcmp(W[j].surname, W[j + 1].surname) > 0) {

                person tmp = W[j];

                W[j] = W[j + 1];

                W[j + 1] = tmp;

            }

        }

    }

    printf ("\n");

    printf("sorted list:\n");

    for (int i = 0; i < w1; i++) {

        printf("%-10s | %-10s | %-5d | %-5d | %-5d\n", W[i].surname, W[i].gender, W[i].suit_size, W[i].shoe_size, W[i].hat_size);

    }

    printf("\n");

    printf("\n");

    printf("Man \n");

    printf("1          |2           |3      |4      |5\n");

    for (int i = 0; i < m1; i++) {

        printf("%-10s | %-10s | %-5d | %-5d | %-5d\n", M[i].surname, M[i].gender, M[i].suit_size, M[i].shoe_size, M[i].hat_size);

    }

    for (int i = 0; i < m1 - 1; i++) {

        for (int j = 0; j < m1 - 1 - i; j++) {

            if (strcmp(M[j].surname, M[j + 1].surname) > 0) {

                person tmp = M[j];

                M[j] = M[j + 1];

                M[j + 1] = tmp;

            }

        }

    }

    printf ("\n");

    printf("sorted list:\n");

    for (int i = 0; i < m1; i++) {

        printf("%-10s | %-10s | %-5d | %-5d | %-5d\n", M[i].surname, M[i].gender, M[i].suit_size, M[i].shoe_size, M[i].hat_size);

    }

}
