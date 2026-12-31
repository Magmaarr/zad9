#include "gauss.h"
#include <math.h> 

int eliminate(Matrix *mat, Matrix *b) {
    int n = mat->r;

    for (int i = 0; i < n; i++) {
        int max_row = i;
        for (int j = i + 1; j < n; j++) {
            if (fabs(mat->data[j][i]) > fabs(mat->data[max_row][i])) {
                max_row = j;
            }
        }

        if (max_row != i) {
            double *tmp_mat = mat->data[i];
            mat->data[i] = mat->data[max_row];
            mat->data[max_row] = tmp_mat;

            double *tmp_b = b->data[i];
            b->data[i] = b->data[max_row];
            b->data[max_row] = tmp_b;
        }
        if (mat->data[i][i] == 0.0) {
            return 1;
        }
        for (int j = i + 1; j < n; j++) {
            double factor = mat->data[j][i] / mat->data[i][i];

            for (int k = i; k < n; k++) {
                mat->data[j][k] -= factor * mat->data[i][k];
            }
            b->data[j][0] -= factor * b->data[i][0];
        }
    }

    return 0;
}