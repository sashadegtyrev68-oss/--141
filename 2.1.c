#include <stdio.h>
#include <math.h>

/** ==================== Именованные константы ==================== */
#define PROMPT_FIRST_NUM     "Введите первое число (a): "
#define PROMPT_SECOND_NUM    "Введите второе число (b): "
#define MENU_TITLE           "\nВыберите, что вычислить:\n"
#define MENU_TEXT_ARITH      "Среднее арифметическое кубов"
#define MENU_TEXT_GEOM       "Среднее геометрическое модулей"
#define MENU_TEXT_BOTH       "Оба значения"
#define MENU_PROMPT          "Ваш выбор: "
#define MSG_INVALID_NUM      "Ошибка: ввод должен быть числом.\n"
#define MSG_INVALID_CHOICE   "Ошибка: нужно выбрать 1, 2 или 3.\n"
#define MSG_RESULT_HEADER    "\n--- Результаты ---\n"
#define MSG_ARITH_RESULT     "Среднее арифметическое кубов = %lf\n"
#define MSG_GEOM_RESULT      "Среднее геометрическое модулей = %lf\n"

/** Перечислимый тип для выбора формулы (номера пунктов берутся отсюда) */
typedef enum
{
    CHOICE_ARITHMETIC = 1,
    CHOICE_GEOMETRIC  = 2,
    CHOICE_BOTH       = 3
} CalculationChoice;

/**
 * @brief Вычисляет среднее арифметическое кубов двух чисел
 *
 * Формула: (a^3 + b^3) / 2
 *
 * @param a первое число
 * @param b второе число
 * @return среднее арифметическое кубов чисел a и b
 */
double getArithmeticMeanOfCubes(const double a, const double b);

/**
 * @brief Вычисляет среднее геометрическое модулей двух чисел
 *
 * Формула: sqrt(|a| * |b|)
 *
 * @param a первое число
 * @param b второе число
 * @return среднее геометрическое модулей чисел a и b
 */
double getGeometricMeanOfAbs(const double a, const double b);

/**
 * @brief Считывает число с клавиатуры
 *
 * При некорректном вводе выводит сообщение об ошибке
 * и завершает программу с кодом 1
 *
 * @return введённое пользователем число
 */
double getValue(void);

/**
 * @brief Считывает выбор пользователя
 *
 * При некорректном вводе возвращает 0
 *
 * @return введённый номер пункта меню; 0, если scanf не смог прочитать число
 */
int getChoice(void);

/**
 * @brief Точка входа в программу
 *
 * Считывает два числа, выводит меню, по выбору пользователя
 * вычисляет и выводит одно или оба значения
 *
 * @return 0, если программа выполнена корректно; 1 при ошибке
 */
int main(void)
{
    printf(PROMPT_FIRST_NUM);
    double a = getValue();
    printf(PROMPT_SECOND_NUM);
    double b = getValue();

    /* Вывод меню: номер из enum, текст из константы */
    printf(MENU_TITLE);
    printf("%d. %s\n", CHOICE_ARITHMETIC, MENU_TEXT_ARITH);
    printf("%d. %s\n", CHOICE_GEOMETRIC,  MENU_TEXT_GEOM);
    printf("%d. %s\n", CHOICE_BOTH,       MENU_TEXT_BOTH);
    printf(MENU_PROMPT);

    int choice = getChoice();

    printf(MSG_RESULT_HEADER);

    switch (choice)
    {
        case CHOICE_ARITHMETIC:
            printf(MSG_ARITH_RESULT, getArithmeticMeanOfCubes(a, b));
            break;

        case CHOICE_GEOMETRIC:
            printf(MSG_GEOM_RESULT, getGeometricMeanOfAbs(a, b));
            break;

        case CHOICE_BOTH:
            printf(MSG_ARITH_RESULT, getArithmeticMeanOfCubes(a, b));
            printf(MSG_GEOM_RESULT, getGeometricMeanOfAbs(a, b));
            break;

        default:
            /* Сюда попадает и выход за 1..3, и нечисловой ввод */
            printf(MSG_INVALID_CHOICE);
            return 1;
    }

    return 0;
}

/**
 * @brief Вычисление среднего арифметического кубов: (a^3 + b^3) / 2
 *
 * @param a первое число
 * @param b второе число
 * @return (a^3 + b^3) / 2
 */
double getArithmeticMeanOfCubes(const double a, const double b)
{
    return (pow(a, 3) + pow(b, 3)) / 2.0;
}

/**
 * @brief Вычисление среднего геометрического модулей: sqrt(|a| * |b|)
 *
 * @param a первое число
 * @param b второе число
 * @return sqrt(|a| * |b|)
 */
double getGeometricMeanOfAbs(const double a, const double b)
{
    return sqrt(fabs(a) * fabs(b));
}

/**
 * @brief Считывание числа с клавиатуры
 * @return введённое число
 */
double getValue(void)
{
    double value = 0.0;
    int scanned = scanf("%lf", &value);

    if (scanned != 1)
    {
        printf(MSG_INVALID_NUM);
        return 1;  
    }

    return value;
}

/**
 * @brief Считывание выбора пользователя
 *
 * @return введённый номер; 0, если scanf не смог прочитать число
 */
int getChoice(void)
{
    int choice = 0;
    int scanned = scanf("%d", &choice);

    if (scanned != 1)
    {
        choice = 0;
    }

    return choice;
}
