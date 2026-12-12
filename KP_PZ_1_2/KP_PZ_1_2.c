/*
 * Автор: Нетёсова Маргарита Сергеевна, группа бИД-261
 * Проверила: Курипта О.В.
 *
 * Курсовой проект по дисциплине "Основы программирования и алгоритмизации"
 * Тема: Разработка программы анализа функций (вариант 21).
 * Подзадачи 1 и 2: вычисление и табулирование функций Y(x) и V(x),
 * построение графика в консоли и расчет функции на массиве аргументов.
 */

#define _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define PI 3.14159265
#define EPS 1e-6
#define WIDTH 50
#define FIX_N 10
#define BIG_VAL 1e9

double func_y(double x);
double func_v(double x);
int calc_tab(int f_num, double xmin, double xmax, double dx, int type, double* pmas_x, double* pmas_y);
int calc_mas(int f_num, double* pmas_x, double* pmas_y, int n);
double find_min(int f_num, double* pmas_x, double* pmas_y, int n);
double find_max(int f_num, double* pmas_x, double* pmas_y, int n);

int main(void)
{
	int choice = 0;         /* выбранный пункт меню */
	int f_num = 1;          /* номер функции: 1 - Y(x), 2 - V(x) */
	int type = 1;           /* вид промежутка или способ задания X */
	int n = 0;              /* количество элементов массива */
	int cap = 0;            /* расчетный размер массива при табуляции */
	int i, j;
	int k = 0;              /* число точек, попавших в ОДЗ */
	int pos = 0;            /* позиция символа '*' на графике */
	int show_tab = 0;       /* флаг вывода таблицы результатов */
	double x = 0.0;         /* аргумент функции в точке */
	double xmin, xmax, dx;  /* границы промежутка и шаг */
	double ymin, ymax;      /* минимум и максимум для графика */
	double* pmas_x = 0;     /* динамический массив аргументов X */
	double* pmas_y = 0;     /* динамический массив значений функции */

	setlocale(LC_CTYPE, "ru_RU.UTF-8");
	srand((unsigned)time(0));

	printf("Программа анализа функций Y(x) и V(x) (вариант 21, ПЗ 1 и ПЗ 2)\n");
	printf("Вычисление в точке, табулирование, график и расчет на массиве X.\n");

	do {
		show_tab = 0;

		printf("\n1. Вычислить значение функции в точке\n");
		printf("2. Таблица значений функции на промежутке\n");
		printf("3. Построить график функции в консоли\n");
		printf("4. Вычислить функцию для массива аргументов (ПЗ 2)\n");
		printf("0. Выход\n");
		printf("Ваш выбор: ");
		scanf("%d", &choice);

		switch (choice) {
		case 1: /* вычисление функции в одной точке */
			printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
			scanf("%d", &f_num);
			printf("Введите x: ");
			scanf("%lf", &x);

			if (f_num == 1 && fabs(x) < EPS) {
				printf("Точка x = %.4lf не входит в ОДЗ\n", x);
			}
			else if (f_num == 1) {
				printf("Y(%.4lf) = %.4lf\n", x, func_y(x));
			}
			else {
				printf("V(%.4lf) = %.4lf\n", x, func_v(x));
			}
			break;

		case 2: /* табулирование функции на промежутке */
			printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
			scanf("%d", &f_num);
			printf("Вид промежутка (1 - [a;b], 2 - (a;b), 3 - [a;b), 4 - (a;b]): ");
			scanf("%d", &type);
			printf("Введите xmin, xmax и шаг dx: ");
			scanf("%lf %lf %lf", &xmin, &xmax, &dx);

			if (xmin >= xmax || dx <= 0.0) {
				printf("Неверные параметры интервала\n");
				break;
			}

			cap = (int)((xmax - xmin) / dx) + 2;
			pmas_x = (double*)malloc(cap * sizeof(double));
			pmas_y = (double*)malloc(cap * sizeof(double));

			n = calc_tab(f_num, xmin, xmax, dx, type, pmas_x, pmas_y);
			show_tab = 1;
			break;

		case 3: /* построение графика функции в консоли */
			printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
			scanf("%d", &f_num);
			printf("Введите xmin, xmax и шаг dx: ");
			scanf("%lf %lf %lf", &xmin, &xmax, &dx);

			if (xmin >= xmax || dx <= 0.0) {
				printf("Неверные параметры интервала\n");
				break;
			}

			cap = (int)((xmax - xmin) / dx) + 2;
			pmas_x = (double*)malloc(cap * sizeof(double));
			pmas_y = (double*)malloc(cap * sizeof(double));

			n = calc_tab(f_num, xmin, xmax, dx, 1, pmas_x, pmas_y);
			ymin = find_min(f_num, pmas_x, pmas_y, n);
			ymax = find_max(f_num, pmas_x, pmas_y, n);

			printf("\nГрафик функции (ymin = %.3lf, ymax = %.3lf)\n", ymin, ymax);
			for (i = 0; i < n; i++) {
				printf("%8.3lf | ", pmas_x[i]);
				if (f_num == 1 && fabs(pmas_x[i]) < EPS) {
					printf("вне ОДЗ\n");
				}
				else {
					if (ymax - ymin < EPS)
						pos = 0;
					else
						pos = (int)((pmas_y[i] - ymin) / (ymax - ymin) * (WIDTH - 1));
					for (j = 0; j < pos; j++)
						printf(" ");
					printf("*\n");
				}
			}

			free(pmas_x);
			free(pmas_y);
			pmas_x = 0;
			pmas_y = 0;
			break;

		case 4: /* вычисление функции для массива аргументов (ПЗ 2) */
			printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
			scanf("%d", &f_num);
			printf("Способ задания X (1 - вручную, 2 - 10 чисел, 3 - случайные): ");
			scanf("%d", &type);

			if (type == 2) {
				n = FIX_N;
			}
			else {
				printf("Сколько элементов: ");
				scanf("%d", &n);
			}

			pmas_x = (double*)malloc(n * sizeof(double));
			pmas_y = (double*)malloc(n * sizeof(double));

			if (type == 1) {
				for (i = 0; i < n; i++) {
					printf("x[%d] = ", i);
					scanf("%lf", &pmas_x[i]);
				}
			}
			else if (type == 2) {
				printf("Введите xmin и шаг dx: ");
				scanf("%lf %lf", &xmin, &dx);
				for (i = 0; i < n; i++)
					pmas_x[i] = xmin + i * dx;
			}
			else {
				printf("Введите xmin и xmax: ");
				scanf("%lf %lf", &xmin, &xmax);
				for (i = 0; i < n; i++)
					pmas_x[i] = xmin + 1.0 * (xmax - xmin) * rand() / RAND_MAX;
			}

			k = calc_mas(f_num, pmas_x, pmas_y, n);
			printf("Вычислено точек в ОДЗ: %d из %d\n", k, n);
			show_tab = 1;
			break;

		case 0: /* завершение работы программы */
			printf("Работа программы завершена.\n");
			break;

		default:
			printf("Нет такого пункта меню.\n");
			break;
		}

		if (show_tab == 1) {
			printf("\n+------------+---------------+\n");
			if (f_num == 1)
				printf("|     X      |     Y(x)      |\n");
			else
				printf("|     X      |     V(x)      |\n");
			printf("+------------+---------------+\n");
			for (i = 0; i < n; i++) {
				if (f_num == 1 && fabs(pmas_x[i]) < EPS)
					printf("| %10.4lf |    вне ОДЗ    |\n", pmas_x[i]);
				else
					printf("| %10.4lf | %13.4lf |\n", pmas_x[i], pmas_y[i]);
			}
			printf("+------------+---------------+\n");
			free(pmas_x);
			free(pmas_y);
			pmas_x = 0;
			pmas_y = 0;
		}
	} while (choice != 0);

	return 0;
}

/*
 * Вычисляет значение функции Y(x) в точке x.
 * x - вещественный аргумент.
 * Возвращает значение Y(x) или 0.0 при попадании в окрестность нуля.
 */
double func_y(double x)
{
	if (fabs(x) < EPS)
		return 0.0;
	return cos(PI * x) / x + x * sin(PI * x);
}

/*
 * Вычисляет значение кусочной функции V(x) в точке x.
 * x - вещественный аргумент.
 * Возвращает значение V(x) по соответствующей ветви.
 */
double func_v(double x)
{
	if (x < 0.0)
		return sqrt(fabs(x));
	else if (x <= 1.0)
		return x / (1.0 + x) - 2.0 * x;
	else
		return fabs(3.0 - x) / (1.0 + x);
}

/*
 * Табулирует выбранную функцию на заданном промежутке.
 * f_num - номер функции (1 или 2); xmin, xmax, dx - границы и шаг;
 * type - вид промежутка (1..4); pmas_x, pmas_y - динамические массивы.
 * Возвращает количество вычисленных точек.
 */
int calc_tab(int f_num, double xmin, double xmax, double dx, int type, double* pmas_x, double* pmas_y)
{
	int n = 0;
	double x_start, x_end, x;

	if (type == 2 || type == 4)
		x_start = xmin + dx;
	else
		x_start = xmin;

	if (type == 2 || type == 3)
		x_end = xmax - EPS;
	else
		x_end = xmax + EPS;

	x = x_start;
	while (x <= x_end) {
		pmas_x[n] = x;
		if (f_num == 1)
			pmas_y[n] = func_y(x);
		else
			pmas_y[n] = func_v(x);
		n++;
		x = x_start + n * dx;
	}
	return n;
}

/*
 * Вычисляет значения выбранной функции для готового массива X.
 * f_num - номер функции; pmas_x, pmas_y - массивы; n - число элементов.
 * Возвращает количество точек, входящих в ОДЗ.
 */
int calc_mas(int f_num, double* pmas_x, double* pmas_y, int n)
{
	int i;
	int k = 0;

	for (i = 0; i < n; i++) {
		if (f_num == 1) {
			pmas_y[i] = func_y(pmas_x[i]);
			if (fabs(pmas_x[i]) >= EPS)
				k++;
		}
		else {
			pmas_y[i] = func_v(pmas_x[i]);
			k++;
		}
	}
	return k;
}

/*
 * Находит минимальное значение функции среди точек ОДЗ.
 * f_num - номер функции; pmas_x, pmas_y - массивы; n - число элементов.
 * Возвращает минимальное значение ymin.
 */
double find_min(int f_num, double* pmas_x, double* pmas_y, int n)
{
	int i;
	double ymin = BIG_VAL;

	for (i = 0; i < n; i++) {
		if (f_num == 1 && fabs(pmas_x[i]) < EPS)
			continue;
		if (pmas_y[i] < ymin)
			ymin = pmas_y[i];
	}
	return ymin;
}

/*
 * Находит максимальное значение функции среди точек ОДЗ.
 * f_num - номер функции; pmas_x, pmas_y - массивы; n - число элементов.
 * Возвращает максимальное значение ymax.
 */
double find_max(int f_num, double* pmas_x, double* pmas_y, int n)
{
	int i;
	double ymax = -BIG_VAL;

	for (i = 0; i < n; i++) {
		if (f_num == 1 && fabs(pmas_x[i]) < EPS)
			continue;
		if (pmas_y[i] > ymax)
			ymax = pmas_y[i];
	}
	return ymax;
}