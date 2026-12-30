#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */

int eliminate(Matrix *mat, Matrix *b){
    int n = mat->r;

    for (int i = 0; i < n; i++) {
        
        int max_row = i;
        double max_value = fabs(mat->data[i][i]);

        for (int a = i + 1; a < n; a++) {
            if (fabs(mat->data[a][i]) > max_value) {
                max_value = fabs(mat->data[a][i]);
                max_row = a;
            }
        }

        if (max_value == 0.0) {
            return 1;
        }

        if (max_row != i) {
            double *temp_row = mat->data[i];
            mat->data[i] = mat->data[max_row];
            mat->data[max_row] = temp_row;

            double temp_b = b->data[i][0];
            b->data[i][0] = b->data[max_row][0];
            b->data[max_row][0] = temp_b;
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