#define _CRT_SECURE_NO_WARNINGS  // только для MSVC
#include <locale.h>
#include <stdio.h>
#include <math.h>

#define STATE_NORMAL   0
#define STATE_WARNING  1
#define N              70
#define X_MIN          1.0
#define X_MAX          8.0
#define Q0             50.0
#define DELTA_Q        11.0

// Прототипы функций
double calc_q(double x);
int check_state(double q, double q0, double delta_q);
int read_x(double* x, double x_min, double x_max);
void calc_stats(const double q[], int from, int to,
double* q_min, int* i_min, double* q_max, int* i_max);

int main(void)
{
    double x = 0.0, q[N];
    double q_min = 0.0, q_max = 0.0;
    int i_min = -1, i_max = -1;
    int i, state;

    setlocale(LC_ALL, "");

    printf("Мониторинг давления инертного газа в реакторе.\n");
    printf("Программа преобразует давление X в индикатор Q и определяет состояние процесса (НОРМА / ПРЕДУПРЕЖДЕНИЕ).\n");
    printf("Введите %d значений давления X, бар (числа от %.0f до %.0f):\n", N, X_MIN, X_MAX);

    for (i = 0; i < N; i++) {
        if (!read_x(&x, X_MIN, X_MAX)) {
            printf("Ошибка: измерение %d, нужно число от %.0f до %.0f.\n", i + 1, X_MIN, X_MAX);
            return 1;
        }
        q[i] = calc_q(x);
        state = check_state(q[i], Q0, DELTA_Q);
        printf("%2d: X = %.2f  Q = %.2f  %s\n", i + 1, x, q[i],
            state == STATE_WARNING ? "ПРЕДУПРЕЖДЕНИЕ" : "НОРМА");
    }

    calc_stats(q, 11, 19, &q_min, &i_min, &q_max, &i_max);
    printf("Q[11..19]: min = %.2f (индекс %d), max = %.2f (индекс %d)\n",
        q_min, i_min, q_max, i_max);

    return 0;
}






// calc_q: преобразует показание давления X (бар) в индикатор Q.


double calc_q(double x)
{
    if (x < 2.0)
        return (x - 2.0) * (x - 2.0) + 10.0;
    if (x <= 5.0)
        return 3.0 * (x - 3.5) + 50.0;
    return 2.0 * sqrt(x - 5.0 + 1.0) + 60.0;
}



// check_state: определяет состояние процесса по абсолютному отклонению Q от q0.

int check_state(double q, double q0, double delta_q)
{
    if (fabs(q - q0) > delta_q)
    {
        return STATE_WARNING;
    }
    else
    {
        return STATE_NORMAL;
    }
}



// read_x: читает одно число с консоли и проверяет, что оно в диапазоне [x_min; x_max].

int read_x(double* x, double x_min, double x_max)
{
    if (scanf("%lf", x) != 1)
        return 0;
    return (*x >= x_min && *x <= x_max);
}



