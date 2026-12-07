#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>

/** ==================== Именованные константы ==================== */
#define PROMPT_X             "Введите значение x: "
#define MSG_INVALID_NUM      "Ошибка: ввод должен быть числом.\n"
#define MSG_DIV_BY_ZERO      "Ошибка: при x < 4 деление на ноль невозможно.\n"
#define MSG_RESULT_HEADER    "\n--- Результат ---\n"
#define MSG_XA               "При x = %lf и a = %lf\n"
#define MSG_Y                "y = %lf\n"

/**
 * @brief Вычисляет значение функции y по заданной формуле
 *
 * Формула с ветвлением:
 *   y = a/x + x²,  если x < 4
 *   y = ax + x³,   если x >= 4
 *
 * @param x значение аргумента
 * @param a значение параметра
 * @return вычисленное значение функции y
 */
double computeY(const double x, const double a);

/**
 * @brief Считывает значение с клавиатуры
 *
 * При некорректном вводе выводит сообщение об ошибке
 * и завершает программу
 *
 * @param prompt сообщение для пользователя; допускается NULL
 * @return введённое пользователем значение
 */
double getValue(const char* prompt);

/**
 * @brief Проверяет, приведёт ли вычисление к делению на ноль
 *
 * @param x значение аргумента
 * @return 1, если x < 4 и x практически равен нулю, иначе 0
 */
int isDivByZero(const double x);

/**
 * @brief Точка входа в программу
 *
 * Считывает x, проверяет на деление на ноль,
 * вычисляет и выводит y
 * @return 0, если программа выполнена корректно; 1 при ошибке
 */
int main(void)
{
    const double A = 2.1;

    double x = getValue(PROMPT_X);

    if (isDivByZero(x))
    {
        printf(MSG_DIV_BY_ZERO);
        return 1;
    }

    double y = computeY(x, A);

    printf(MSG_RESULT_HEADER);
    printf(MSG_XA, x, A);
    printf(MSG_Y, y);

    return 0;
}

/**
 * @brief Вычисление y по формуле с ветвлением.
 *
 * @param x значение аргумента
 * @param a значение параметра
 * @return вычисленное значение y
 */
double computeY(const double x, const double a)
{
    if (x < 4.0)
    {
        return a / x + pow(x, 2);
    }
    else
    {
        return a * x + pow(x, 3);
    }
}

/**
 * @brief Проверка деления на ноль через fabs и DBL_EPSILON
 * @param x значение аргумента
 * @return 1, если деление на ноль возможно, иначе 0
 */
int isDivByZero(const double x)
{
    return x < 4.0 && fabs(x) < DBL_EPSILON;
}

/**
 * @brief Считывание значения с клавиатуры
 * @param prompt сообщение для пользователя; допускается NULL
 * @return введённое значение
 */
double getValue(const char* prompt)
{
    double value = 0.0;

    /* printf("%s", NULL) — UB, поэтому печатаем только если prompt != NULL. */
    if (prompt != NULL)
    {
        printf("%s", prompt);
    }

    int scanned = scanf("%lf", &value);
    if (scanned != 1)
    {
        printf(MSG_INVALID_NUM);
        exit(1);  
    }

    return value;
}
