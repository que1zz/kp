#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <math.h>


#define STATE_NORMAL  0
#define STATE_WARNING 1

/* Прототипы функций */
double calc_q(double x);
int check_state(double q, double q0, double delta_q);
void print_state(int state);

int main(void)
{
    const double x_min = 1.0, x_max = 8.0;
    const double q0 = 50.0, delta_q = 11.0;
    double x = 0.0, q;
    int state;

    setlocale(LC_CTYPE, "Russian");

    printf("Мониторинг давления инертного газа в реакторе.\n");
    printf("Программа преобразует давление X в индикатор Q и определяет состояние процесса (НОРМА / ПРЕДУПРЕЖДЕНИЕ).\n");
    printf("Введите давление X, бар (число от %.0f до %.0f): ", x_min, x_max);

    if (scanf("%lf", &x) != 1) {
        printf("Ошибка: нужно ввести число.\n");
        return 1;
    }
    if (!(x >= x_min && x <= x_max)) {
        printf("Ошибка: значение x должно быть в диапазоне от %.0f до %.0f бар.\n",
            x_min, x_max);
        return 1;
    }

    q = calc_q(x);
    state = check_state(q, q0, delta_q);

    printf("q = %.2f\n", q);
    print_state(state);
    return 0;
}

/* Преобразование показания X в индикатор Q */
double calc_q(double x)
{
    if (x < 2.0) {
        return (x - 2.0) * (x - 2.0) + 10.0;
    }
    else if (x <= 5.0) {
        return 3.0 * (x - 3.5) + 50.0;
    }
    else {
        return 2.0 * sqrt(x - 5.0 + 1.0) + 60.0;
    }
}

/* Определяет состояние процесса по отклонению Q от базового значения q0 */
int check_state(double q, double q0, double delta_q)
{
    if (fabs(q - q0) > delta_q) {
        return STATE_WARNING;
    }
    return STATE_NORMAL;
}

/* Выводит название состояния */
void print_state(int state)
{
    if (state == STATE_WARNING) {
        printf("Состояние: ПРЕДУПРЕЖДЕНИЕ\n");
    }
    else {
        printf("Состояние: НОРМА\n");
    }
}
