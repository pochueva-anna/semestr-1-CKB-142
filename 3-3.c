#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

/*
* @brief считывает введённое значение и проверяет его на корректность
* @return считанное значение
*/
double getValue();

/*
* @brief проверяет, что начальное число меньше конечного
* @param xbegin - начало интервала, xend - конец интервала
*/
void checkSegment(const double xbegin,const double xend);

/*
* @brief проверяет, что шаг больше нуля
* @param step - величина шага
*/
void checkStep(const double step);

/**
 * @brief проверяет, что e положительна
 * @param e точность вычислений
 */
void checkEpsilon(const double e);

/**
 * @brief вычисляет рекуррентный множитель для перехода к следующему члену ряда
 * @param x значение аргумента функции
 * @param n индекс текущего члена ряда
 * @return рекуррентный коэффициент
 */
double getCoef(const double x, const int n);

/**
 * @brief вычисляет сумму ряда в точке x с заданной точностью e
 * @param x значение аргумента функции
 * @param e точность вычислений
 * @return сумма ряда в точке x
 */
double sumE(const double x, const double e);


/*
* @brief точка входа в программу
* @return возвращает 0, если программа выполненна корректно
*/
int main()
{
    double xbegin = getValue();
    double xend = getValue();
    double step = getValue();
    double e = getValue();

    checkSegment(xbegin, xend);
    checkStep(step);
    checkEpsilon(e);

    for (double x = xbegin; x < xend + step - DBL_EPSILON; x += step)
    {
        printf("x = %f cos(x) = %lf sum = %lf\n", x, cos(x), sumE(x, e));
    }

    return 0;
}

double getValue()
{
    double value = 0;
    if (scanf("%lf", &value)!= 1)
    {
        printf("Input error");
        exit(1);
    }
    return value;
}

void checkSegment(const double xbegin, const double xend)
{
    if (xbegin >= xend - DBL_EPSILON)
    {
        printf("Error, segment begin have to be less segment end");
        exit(1);
    }
}

void checkStep(const double step)
{
    if (step <= DBL_EPSILON)
    {
        printf("Error, step have to be > 0");
        exit(1);
    }
}

void checkEpsilon(const double e)
{
    if (e <= DBL_EPSILON)
    {
        printf("Error, e has to be positive");
        exit(1);
    }
}

double getCoef(const double x, const int n)
{
    return -(x * x) / ((2 * n + 1) * (2 * n + 2));
}

double sumE(const double x, const double e)
{
    double a = 1.0;
    double result = 0.0;
    for (int n = 0; fabs(result - cos(x)) >= e + DBL_EPSILON; n++)
    {
        result += a;
        a *= getCoef(x, n);
    }

    return result;
}



