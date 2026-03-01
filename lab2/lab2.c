#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void)
{
    long long a, c, m, X0;
    int n, K;

    printf("Enter a c m X0 n K: ");
    scanf("%lld %lld %lld %lld %d %d", &a, &c, &m, &X0, &n, &K);

    /* Масив частот для значень 0..n-1 */
    int *freq = (int *)calloc(n, sizeof(int));
    if (!freq) { fprintf(stderr, "Memory error\n"); return 1; }

    /* Генерування послідовності LCG */
    long long Xk = X0;
    for (int i = 0; i < K; i++) {
        Xk = (a * Xk + c) % m;
        int val = (int)(Xk % n);
        freq[val]++;
    }

    /* 1. Частота появи кожного випадкового значення (перші 10) */
    printf("Frequency:\n");
    for (int i = 0; i < 10 && i < n; i++) {
        printf("  %d: %d\n", i, freq[i]);
    }

    /* 2. Імовірність появи випадкових величин (перші 10) */
    double *prob = (double *)calloc(n, sizeof(double));
    if (!prob) { fprintf(stderr, "Memory error\n"); free(freq); return 1; }

    for (int i = 0; i < n; i++) {
        prob[i] = (double)freq[i] / K;
    }

    printf("Probability:\n");
    for (int i = 0; i < 10 && i < n; i++) {
        printf("  %d: %.4f\n", i, prob[i]);
    }

    /* 3. Математичне сподівання: MX = sum(x_i * p_i) */
    double MX = 0.0;
    for (int i = 0; i < n; i++) {
        MX += (double)i * prob[i];
    }
    printf("MX = %.4f\n", MX);

    /* 4. Дисперсія: DX = sum((x_i - MX)^2 * p_i) */
    double DX = 0.0;
    for (int i = 0; i < n; i++) {
        double diff = (double)i - MX;
        DX += diff * diff * prob[i];
    }
    printf("DX = %.4f\n", DX);

    /* 5. Середньоквадратичне відхилення: sigma = sqrt(DX) */
    double sigma = sqrt(DX);
    printf("Sigma = %.4f\n", sigma);

    free(freq);
    free(prob);

    system("pause");
    return 0;
}
