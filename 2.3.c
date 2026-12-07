#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>

/**
 * @brief Считывает значение с клавиатуры
 *
 * При некорректном вводе выводит сообщение об ошибке
 * и завершает программу
 *
 * @param prompt сообщение для пользователя
 * @return введённое значение типа double
 */
double getValue(const char* prompt);

/**
 * @brief Проверяет, что все стороны положительны
 *
 * @param a длина стороны a
 * @param b длина стороны b
 * @param c длина стороны c
 * @return 1, если все стороны > 0, иначе 0
 */
int isSidesPositive(const double a, const double b, const double c);

/**
 * @brief Проверяет существование треугольника по неравенству треугольника
 *
 * @param a длина стороны a
 * @param b длина стороны b
 * @param c длина стороны c
 * @return 1, если треугольник НЕ существует, 0 иначе
 */
int isTriangleInvalid(const double a, const double b, const double c);

/**
 * @brief Сравнивает два double с относительным эпсилон-зазором
 *
 * @param u первое значение
 * @param v второе значение
 * @return 1, если значения практически равны, иначе 0
 */
int isEqualDouble(const double u, const double v);

/**
 * @brief Определяет, является ли треугольник прямоугольным
 *
 * @param a длина стороны a
 * @param b длина стороны b
 * @param c длина стороны c
 * @return длина гипотенузы, если треугольник прямоугольный, иначе 0.0
 */
double isRightTriangle(const double a, const double b, const double c);

/**
 * @brief Точка входа в программу
 *
 * Считывает три стороны треугольника, проверяет корректность,
 * определяет, является ли треугольник прямоугольным
 *
 * @return 0, если программа выполнена корректно; 1 при ошибке
 */
int main(void)
{
    double a = getValue("Введите сторону a: ");
    double b = getValue("Введите сторону b: ");
    double c = getValue("Введите сторону c: ");

    if (!isSidesPositive(a, b, c))
    {
        printf("Ошибка: все стороны должны быть положительными числами.\n");
        return 1;
    }

    if (isTriangleInvalid(a, b, c))
    {
        printf("Ошибка: треугольник с такими сторонами не существует.\n");
        return 1;
    }

    double hypotenuse = isRightTriangle(a, b, c);

    if (hypotenuse > 0.0)
    {
        printf("\n--- Результат ---\n");
        printf("Треугольник является прямоугольным.\n");
        printf("Гипотенуза равна: %lf\n", hypotenuse);
    }
    else
    {
        printf("\n--- Результат ---\n");
        printf("Треугольник НЕ является прямоугольным.\n");
    }

    return 0;
}

/**
 * @brief Считывание значения с клавиатуры
 *
 * @param prompt сообщение для пользователя
 * @return введённое значение
 */
double getValue(const char* prompt)
{
    double value = 0.0;

    if (prompt == NULL)
    {
        printf("Ошибка: некорректное сообщение (NULL-указатель).\n");
        exit(1);
    }

    printf("%s", prompt);

    int scanned = scanf("%lf", &value);
    if (scanned != 1)
    {
        printf("Некорректный ввод, ожидалось число.\n");
        exit(1);  
    }

    return value;
}

/**
 * @brief Проверка положительности всех сторон
 *
 * @param a длина стороны a
 * @param b длина стороны b
 * @param c длина стороны c
 * @return 1, если все стороны > 0, иначе 0
 */
int isSidesPositive(const double a, const double b, const double c)
{
    return a > 0.0 && b > 0.0 && c > 0.0;
}

/**
 * @brief Проверка существования треугольника по неравенству треугольника
 *
 * @param a длина стороны a
 * @param b длина стороны b
 * @param c длина стороны c
 * @return 1, если треугольник НЕ существует, 0 иначе
 */
int isTriangleInvalid(const double a, const double b, const double c)
{
    return a + b <= c || a + c <= b || b + c <= a;
}

/**
 * @brief Относительное сравнение двух double
 *
 * @param u первое значение
 * @param v второе значение
 * @return 1, если значения практически равны, иначе 0
 */
int isEqualDouble(const double u, const double v)
{
    return fabs(u - v) <= DBL_EPSILON * fmax(fabs(u), fabs(v));
}

/**
 * @brief Определение прямоугольности треугольника по теореме Пифагора
 *
 * Находит наибольшую сторону (гипотенузу) и проверяет равенство
 * leg1² + leg2² == hyp² с учётом погрешности double
 *
 * @param a длина стороны a
 * @param b длина стороны b
 * @param c длина стороны c
 * @return длина гипотенузы, если треугольник прямоугольный, иначе 0.0
 */
double isRightTriangle(const double a, const double b, const double c)
{
    double hyp = a;
    double leg1 = b;
    double leg2 = c;

    if (b >= a && b >= c)
    {
        hyp = b;
        leg1 = a;
        leg2 = c;
    }
    else if (c >= a && c >= b)
    {
        hyp = c;
        leg1 = a;
        leg2 = b;
    }

    return isEqualDouble(leg1 * leg1 + leg2 * leg2, hyp * hyp) ? hyp : 0.0;
}
