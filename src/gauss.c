#include "gauss.h"

/**
 * Zwraca 0 - eliminacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
    int k, i, j;
    int n = mat->r;
    double m;

    for (k = 0; k < n; k++) {
        if (mat->data[k][k] == 0.0)
            return 1;
        for (i = k + 1; i < n; i++) {
            m = mat->data[i][k] / mat->data[k][k];
            mat->data[i][k] = 0.0;
            for (j = k + 1; j < n; j++)
                mat->data[i][j] -= m * mat->data[k][j];
            b->data[i][0] -= m * b->data[k][0];
        }
    }
    return 0;
}