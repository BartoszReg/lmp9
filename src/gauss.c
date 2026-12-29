#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - eliminacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
    int k, i, j;
    int n = mat->r;
    double m;

    for (k = 0; k < n; k++) {
        int max = k;
        double *w;
        for (i = k + 1; i < n; i++)
            if (fabs(mat->data[i][k]) > fabs(mat->data[max][k]))
                max = i;
        if (mat->data[max][k] == 0.0)
            return 1;
        w = mat->data[k];
        mat->data[k] = mat->data[max];
        mat->data[max] = w;
        w = b->data[k];
        b->data[k] = b->data[max];
        b->data[max] = w;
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