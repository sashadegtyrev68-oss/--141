#include <stdio.h>
#include <math.h>
#include <float.h> 

/** ==================== Именованные константы ==================== */
#define PROMPT_X             "Введите значение x: "
#define MSG_INVALID_NUM      "Ошибка: ввод должен быть числом.\n"
#define MSG_DIV_BY_ZERO      "Ошибка: при x < 4 деление на ноль невозможно.\n"
#define MSG_RESULT_HEADER    "\n--- Результат ---\n"
#define MSG_XA               "При x = %lf и a = %lf\n"
#define MSG_Y                "y = %lf\n"

/**
 * @brief вычисляет значение функции y по заданной формуле
 */
double computeY(const double x, const double a);

/**
 * @brief считывает значение с клавиатуры
 * @param prompt - сообщение для пользователя; допускается NULL
 */
double getValue(const char* prompt);

/**
 * @brief проверяет, приведёт ли вычисление к делению на ноль
 * @return 1, если x < 4 и x практически равен нулю, иначе 0
 */
int isDivByZero(const double x);

/**
 * @brief точка входа в программу
 * @return 0, если программа выполнена корректно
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
 * @brief вычисление y по формуле с ветвлением
 *        y = a/x + x², если x < 4
 *        y = ax + x³, если x >= 4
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
 * @brief double с нулём сравнивается через fabs и DBL_EPSILON, не через ==
 */
int isDivByZero(const double x)
{
    return x < 4.0 && fabs(x) < DBL_EPSILON;
}

/**
 * @brief считывание значения с клавиатуры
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
    }

    return value;
}
