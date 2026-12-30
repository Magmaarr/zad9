#include <stdio.h>
#include "backsubst.h"
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {
	int i, j, n;
    double sum;

    if (x == NULL || mat == NULL || b == NULL)
        return 2;
    if (mat->r != mat->c || mat->r <= 0 ||
        b->r != mat->r || b->c != 1 ||
        x->r != mat->r || x->c != 1)
        return 2;

    n = mat->r;
    for (i = n - 1; i >= 0; i--) {
        if (mat->data[i][i] == 0.0) {
            fprintf(stderr, "Blad: dzielenie przez 0 na diagonali (wiersz %d).\n", i);
            return 1;
        }
        sum = b->data[i][0];
        for (j = i + 1; j < n; j++) {
            sum -= mat->data[i][j] * b->data[j][0];
        }

        b->data[i][0] = sum / mat->data[i][i];
    }
	for (i =0; i < x->r; i++) {
		x->data[i][0] = b->data[i][0];
	}
	return 0;
}


