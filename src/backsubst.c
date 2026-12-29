#include "backsubst.h"

/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - blad dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - blad nieprawidlowych rozmiarow macierzy
 */
int backsubst(Matrix *x, Matrix *mat, Matrix *b) {
    int i, j;
    int n = mat->r;
    double s;

    if (mat->r != mat->c || b->r != n || x->r != n)
        return 2;

    for (i = n - 1; i >= 0; i--) {
        if (mat->data[i][i] == 0.0)
            return 1;
        s = b->data[i][0];
        for (j = i + 1; j < n; j++)
            s -= mat->data[i][j] * x->data[j][0];
        x->data[i][0] = s / mat->data[i][i];
    }
    return 0;
}