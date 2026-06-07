#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

int primo(long int n)
{
    long int i;

    int isPrime = 1;
#pragma omp parallel for shared(isPrime) schedule(dynamic, 10) num_threads(4)
    for (i = 3; i < (long int)(sqrt(n) + 1); i += 2)
    {
        if (!isPrime)
        {
            continue;
        }

        if (n % i == 0)
        {
#pragma omp atomic write
            isPrime = 0;
        }
    }

    return isPrime;
}

int main(int argc, char *argv[])
{
    double t_inicio, t_fim;
    long int i, n, total = 0;

    if (argc < 2)
    {
        printf("Valor inválido! Entre com o valor do maior inteiro\n");
        return 0;
    }
    else
    {
        n = strtol(argv[1], (char **)NULL, 10);
    }
    t_inicio = omp_get_wtime();

#pragma omp parallel for reduction(+ : total) schedule(dynamic, 10) num_threads(4)
    for (i = 3; i <= n; i += 2)
        if (primo(i) == 1)
            total++;

    total += 1;
    t_fim = omp_get_wtime();
    printf("DYNAMIC:\n");
    printf("Quant. de primos entre 1 e %ld: %ld \n", n, total);
    printf("Tempo de execução: %f \n", t_fim - t_inicio);
    return (0);
}
