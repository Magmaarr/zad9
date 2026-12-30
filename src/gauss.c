#include "gauss.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */

int eliminate(Matrix *mat, Matrix *b){
    int n = mat->r;

    for (int i = 0; i < n; i++) {
        
        if (mat->data[i][i] == 0.0) {
            return 1;
        }

        for (int j = i + 1; j < n; j++) {
            double factor = mat->data[j][i] / mat->data[i][i];

            // Odejmowanie wiersza i*factor od j
            for (int k = i; k < n; k++) {
                mat->data[j][k] -= factor * mat->data[i][k];
            }
            // to samo tylko z wektorem b
            b->data[j][0] -= factor * b->data[i][0];
        }
    }

    return 0;
}