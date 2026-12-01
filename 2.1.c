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
 * @brief вычисляет среднее арифметическое кубов двух чисел
 */
double getArithmeticMeanOfCubes(const double a, const double b);

/**
 * @brief вычисляет среднее геометрическое модулей двух чисел
 */
double getGeometricMeanOfAbs(const double a, const double b);

/**
 * @brief считывает число с клавиатуры (одна попытка, без циклов)
 */
double getValue(void);

/**
 * @brief считывает выбор пользователя (одна попытка, без циклов)
 * @return введенный номер; 0, если scanf не смог прочитать число
 */
int getChoice(void);

/**
 * @brief точка входа в программу
 * @return 0, если программа выполнена корректно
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
 * @brief вычисление среднего арифметического кубов: (a^3 + b^3) / 2
 */
double getArithmeticMeanOfCubes(const double a, const double b)
{
    return (pow(a, 3) + pow(b, 3)) / 2.0;
}

/**
 * @brief вычисление среднего геометрического модулей: sqrt(|a| * |b|)
 */
double getGeometricMeanOfAbs(const double a, const double b)
{
    return sqrt(fabs(a) * fabs(b));
}

/**
 * @brief считывание числа
 */
double getValue(void)
{
    double value = 0.0;
    int scanned = 0;

    scanned = scanf("%lf", &value);
    if (scanned != 1)
    {
        printf(MSG_INVALID_NUM);
    }

    return value;
}

/**
 * @brief считывание выбора
 */
int getChoice(void)
{
    int choice = 0;
    int scanned = 0;

    scanned = scanf("%d", &choice);
    if (scanned != 1)
    {
        choice = 0; 
    }

    return choice;
}
