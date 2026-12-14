/*
 * Автор: Нетёсова Маргарита Сергеевна, группа бИД-261
 * Проверила: Курипта О.В.
 *
 * Курсовой проект по дисциплине "Основы программирования и алгоритмизации"
 * Тема: Разработка программы анализа функций (вариант 21).
 * Программа вычисляет и табулирует функции Y(x) и V(x), строит график
 * в консоли, рассчитывает функцию на массиве аргументов, работает с файлами,
 * выполняет поиск максимума, линейный поиск и обработку массива целых чисел.
 */

#define _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EPS 1e-12
#define WIDTH 50
#define FIX_N 10
#define MAX_FILE_N 100
#define NAME_LEN 64
#define DIV_YES 5
#define DIV_NO 7

typedef double (*TFun)(double);

double func_y(double x);
double func_v(double x);
int calc_tab(TFun pf, double xmin, double xmax, double dx, int type, double *pmas_x, double *pmas_y);
int calc_mas(TFun pf, double *pmas_x, double *pmas_y, int n);
double find_min(TFun pf, double *pmas_x, double *pmas_y, int n);
double find_max(TFun pf, double *pmas_x, double *pmas_y, int n);
int read_file_x(char *pfname, double *pmas_x, int max_n);
int save_tab_file(char *pfname, TFun pf, double *pmas_x, double *pmas_y, int n);
int search_x(TFun pf, double *pmas_x, double *pmas_y, int n, double y_find, double tol);
int count_task3(int *pmas_int, int n);
int sum_task3(int *pmas_int, int n);

int main(void)
{
	int choice = 0;         /* выбранный пункт главного меню */
	int f_num = 1;          /* номер функции: 1 - Y(x), 2 - V(x) */
	int type = 1;           /* вид промежутка или способ задания X */
	int n = 0;              /* количество элементов массива */
	int cap = 0;            /* расчетный размер массива при табуляции */
	int i, j;
	int k = 0;              /* число точек в ОДЗ или записанных строк */
	int pos = 0;            /* позиция символа '*' на графике */
	int zero_pos = -1;      /* позиция оси Y = 0 на графике */
	int idx = -1;           /* индекс найденного элемента при поиске */
	int show_tab = 0;       /* флаг вывода таблицы результатов */
	int kol = 0;            /* количество подходящих целых чисел */
	int sum = 0;            /* сумма подходящих целых чисел */
	double x = 0.0;         /* аргумент функции в точке */
	double xmin, xmax, dx;  /* границы промежутка и шаг */
	double ymin, ymax;      /* минимум и максимум значений функции */
	double y_find, tol;     /* искомое значение функции и точность */
	double *pmas_x = 0;     /* динамический массив аргументов X */
	double *pmas_y = 0;     /* динамический массив значений функции */
	int *pmas_int = 0;      /* динамический массив целых чисел */
	TFun pf = 0;            /* указатель на выбранную функцию */
	char fname[NAME_LEN];   /* имя файла для чтения или записи */

	setlocale(LC_CTYPE, "ru_RU.UTF-8");
	srand((unsigned)time(0));

	printf("==================================================================\n");
	printf("  Программа анализа математических функций (вариант 21)\n");
	printf("  Вычисление, табулирование, график, файлы и обработка массивов\n");
	printf("==================================================================\n");
	printf("  Y(x) = cos(pi * x) / x + x * sin(pi * x),  x != 0\n");
	printf("         / sqrt(|x|),         если x < 0\n");
	printf("  V(x) = | x / (1 + x) - 2*x, если 0 <= x <= 1\n");
	printf("         \\ |3 - x| / (1 + x), если x > 1\n");
	printf("==================================================================\n");

	do {
		show_tab = 0;

		printf("\n--- Подзадача 1: исследование функции ---\n");
		printf("1. Вычислить значение функции в точке\n");
		printf("2. Таблица значений функции на промежутке\n");
		printf("3. Построить график функции в консоли\n");
		printf("--- Подзадача 2: массив аргументов X ---\n");
		printf("4. Вычислить функцию для массива аргументов\n");
		printf("--- Подзадача 3: дополнительные опции ---\n");
		printf("5. Считать аргументы X из файла и вычислить функцию\n");
		printf("6. Сохранить таблицу значений функции в файл\n");
		printf("7. Найти максимальное значение функции на промежутке\n");
		printf("8. Линейный поиск аргумента X по значению функции\n");
		printf("9. Индивидуальное задание: массив целых чисел\n");
		printf("0. Выход\n");
		printf("Ваш выбор: ");
		scanf("%d", &choice);

		if (choice >= 1 && choice <= 8) {
			printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
			scanf("%d", &f_num);
			if (f_num == 1) {
				pf = func_y;
			} else if (f_num == 2) {
				pf = func_v;
			} else {
				printf("Неверный номер функции\n");
				continue;
			}
		}

		switch (choice) {
		case 1: /* вычисление функции в одной точке */
			printf("Введите x: ");
			scanf("%lf", &x);

			if (pf == func_y && fabs(x) < EPS) {
				printf("Точка x = %.4lf не входит в ОДЗ\n", x);
			} else if (pf == func_y) {
				printf("Y(%.4lf) = %.4lf\n", x, pf(x));
			} else {
				printf("V(%.4lf) = %.4lf\n", x, pf(x));
			}
			break;

		case 2: /* табулирование функции на промежутке */
			printf("Вид промежутка (1 - [a;b], 2 - (a;b), 3 - [a;b), 4 - (a;b]): ");
			scanf("%d", &type);
			if (type < 1 || type > 4) {
				printf("Неверный вид промежутка\n");
				break;
			}
			printf("Введите xmin, xmax и шаг dx: ");
			scanf("%lf %lf %lf", &xmin, &xmax, &dx);

			if (xmin >= xmax || dx <= 0.0) {
				printf("Неверные параметры интервала\n");
				break;
			}

			cap = (int)((xmax - xmin) / dx) + 2;
			pmas_x = (double *)malloc(cap * sizeof(double));
			pmas_y = (double *)malloc(cap * sizeof(double));

			n = calc_tab(pf, xmin, xmax, dx, type, pmas_x, pmas_y);
			show_tab = 1;
			break;

		case 3: /* построение графика функции в консоли */
			printf("Введите xmin, xmax и шаг dx: ");
			scanf("%lf %lf %lf", &xmin, &xmax, &dx);

			if (xmin >= xmax || dx <= 0.0) {
				printf("Неверные параметры интервала\n");
				break;
			}

			cap = (int)((xmax - xmin) / dx) + 2;
			pmas_x = (double *)malloc(cap * sizeof(double));
			pmas_y = (double *)malloc(cap * sizeof(double));

			n = calc_tab(pf, xmin, xmax, dx, 1, pmas_x, pmas_y);
			ymin = find_min(pf, pmas_x, pmas_y, n);
			ymax = find_max(pf, pmas_x, pmas_y, n);

			zero_pos = -1;
			if (ymin <= 0.0 && ymax >= 0.0 && ymax - ymin >= EPS)
				zero_pos = (int)((0.0 - ymin) / (ymax - ymin) * (WIDTH - 1));

			printf("\nГрафик функции (ymin = %.3lf, ymax = %.3lf)\n", ymin, ymax);
			for (i = 0; i < n; i++) {
				printf("%8.3lf | ", pmas_x[i]);
				if (pf == func_y && fabs(pmas_x[i]) < EPS) {
					printf("вне ОДЗ\n");
				} else {
					if (ymax - ymin < EPS)
						pos = 0;
					else
						pos = (int)((pmas_y[i] - ymin) / (ymax - ymin) * (WIDTH - 1));
					for (j = 0; j < WIDTH; j++) {
						if (j == pos)
							printf("*");
						else if (fabs(pmas_x[i]) < EPS && j == zero_pos)
							printf("+");
						else if (fabs(pmas_x[i]) < EPS)
							printf("-");
						else if (j == zero_pos)
							printf("|");
						else
							printf(" ");
					}
					printf("\n");
				}
			}

			free(pmas_x);
			free(pmas_y);
			pmas_x = 0;
			pmas_y = 0;
			break;

		case 4: /* вычисление функции для массива аргументов (ПЗ 2) */
			printf("Способ задания X (1 - вручную, 2 - 10 чисел, 3 - случайные): ");
			scanf("%d", &type);

			if (type == 1) {
				printf("Сколько элементов: ");
				scanf("%d", &n);
				if (n <= 0) {
					printf("Количество элементов должно быть больше 0\n");
					break;
				}
				pmas_x = (double *)malloc(n * sizeof(double));
				pmas_y = (double *)malloc(n * sizeof(double));
				for (i = 0; i < n; i++) {
					printf("x[%d] = ", i);
					scanf("%lf", &pmas_x[i]);
				}
			} else if (type == 2) {
				printf("Введите xmin и шаг dx: ");
				scanf("%lf %lf", &xmin, &dx);
				if (dx <= 0.0) {
					printf("Шаг dx должен быть больше 0\n");
					break;
				}
				n = FIX_N;
				pmas_x = (double *)malloc(n * sizeof(double));
				pmas_y = (double *)malloc(n * sizeof(double));
				for (i = 0; i < n; i++)
					pmas_x[i] = xmin + i * dx;
			} else if (type == 3) {
				printf("Сколько элементов: ");
				scanf("%d", &n);
				printf("Введите xmin и xmax: ");
				scanf("%lf %lf", &xmin, &xmax);
				if (n <= 0 || xmin >= xmax) {
					printf("Неверные параметры генерации\n");
					break;
				}
				pmas_x = (double *)malloc(n * sizeof(double));
				pmas_y = (double *)malloc(n * sizeof(double));
				for (i = 0; i < n; i++)
					pmas_x[i] = xmin + 1.0 * (xmax - xmin) * rand() / RAND_MAX;
			} else {
				printf("Неверный способ задания массива\n");
				break;
			}

			k = calc_mas(pf, pmas_x, pmas_y, n);
			printf("Вычислено точек в ОДЗ: %d из %d\n", k, n);
			show_tab = 1;
			break;

		case 5: /* считывание аргументов X из файла (ПЗ 3) */
			printf("Введите имя входного файла (например, input.txt): ");
			scanf("%s", fname);

			pmas_x = (double *)malloc(MAX_FILE_N * sizeof(double));
			pmas_y = (double *)malloc(MAX_FILE_N * sizeof(double));

			n = read_file_x(fname, pmas_x, MAX_FILE_N);
			if (n <= 0) {
				printf("Не удалось прочитать данные из файла\n");
				free(pmas_x);
				free(pmas_y);
				pmas_x = 0;
				pmas_y = 0;
				break;
			}

			k = calc_mas(pf, pmas_x, pmas_y, n);
			printf("Считано из файла: %d, точек в ОДЗ: %d\n", n, k);
			show_tab = 1;
			break;

		case 6: /* вывод таблицы значений функции в файл (ПЗ 3) */
			printf("Введите xmin, xmax и шаг dx: ");
			scanf("%lf %lf %lf", &xmin, &xmax, &dx);
			printf("Введите имя выходного файла (например, output.txt): ");
			scanf("%s", fname);

			if (xmin >= xmax || dx <= 0.0) {
				printf("Неверные параметры интервала\n");
				break;
			}

			cap = (int)((xmax - xmin) / dx) + 2;
			pmas_x = (double *)malloc(cap * sizeof(double));
			pmas_y = (double *)malloc(cap * sizeof(double));

			n = calc_tab(pf, xmin, xmax, dx, 1, pmas_x, pmas_y);
			k = save_tab_file(fname, pf, pmas_x, pmas_y, n);
			if (k > 0)
				printf("Таблица сохранена в файл %s (строк: %d)\n", fname, k);
			else
				printf("Ошибка открытия файла для записи\n");

			free(pmas_x);
			free(pmas_y);
			pmas_x = 0;
			pmas_y = 0;
			break;

		case 7: /* определение максимального значения функции (ПЗ 3) */
			printf("Введите xmin, xmax и шаг dx: ");
			scanf("%lf %lf %lf", &xmin, &xmax, &dx);

			if (xmin >= xmax || dx <= 0.0) {
				printf("Неверные параметры интервала\n");
				break;
			}

			cap = (int)((xmax - xmin) / dx) + 2;
			pmas_x = (double *)malloc(cap * sizeof(double));
			pmas_y = (double *)malloc(cap * sizeof(double));

			n = calc_tab(pf, xmin, xmax, dx, 1, pmas_x, pmas_y);
			ymax = find_max(pf, pmas_x, pmas_y, n);
			printf("Максимальное значение функции на [%.2lf; %.2lf]: %.4lf\n", xmin, xmax, ymax);

			free(pmas_x);
			free(pmas_y);
			pmas_x = 0;
			pmas_y = 0;
			break;

		case 8: /* линейный поиск аргумента X по значению функции (ПЗ 3) */
			printf("Введите xmin, xmax и шаг dx: ");
			scanf("%lf %lf %lf", &xmin, &xmax, &dx);
			printf("Введите искомое значение функции и точность: ");
			scanf("%lf %lf", &y_find, &tol);

			if (xmin >= xmax || dx <= 0.0 || tol <= 0.0) {
				printf("Неверные параметры поиска\n");
				break;
			}

			cap = (int)((xmax - xmin) / dx) + 2;
			pmas_x = (double *)malloc(cap * sizeof(double));
			pmas_y = (double *)malloc(cap * sizeof(double));

			n = calc_tab(pf, xmin, xmax, dx, 1, pmas_x, pmas_y);
			idx = search_x(pf, pmas_x, pmas_y, n, y_find, tol);
			if (idx >= 0)
				printf("Найдено: x = %.4lf, f(x) = %.4lf\n", pmas_x[idx], pmas_y[idx]);
			else
				printf("Значение не найдено с заданной точностью\n");

			free(pmas_x);
			free(pmas_y);
			pmas_x = 0;
			pmas_y = 0;
			break;

		case 9: /* индивидуальное задание: массив целых чисел (ПЗ 3) */
			printf("Сколько целых чисел: ");
			scanf("%d", &n);
			if (n <= 0) {
				printf("Размер массива должен быть больше 0\n");
				break;
			}

			pmas_int = (int *)malloc(n * sizeof(int));
			for (i = 0; i < n; i++) {
				printf("a[%d] = ", i);
				scanf("%d", &pmas_int[i]);
			}

			kol = count_task3(pmas_int, n);
			sum = sum_task3(pmas_int, n);
			printf("Количество (кратны 5, не кратны 7): %d\n", kol);
			printf("Сумма этих элементов: %d\n", sum);
			free(pmas_int);
			pmas_int = 0;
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
			if (pf == func_y)
				printf("|     X      |     Y(x)      |\n");
			else
				printf("|     X      |     V(x)      |\n");
			printf("+------------+---------------+\n");
			for (i = 0; i < n; i++) {
				if (pf == func_y && fabs(pmas_x[i]) < EPS)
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
	if (x < -EPS)
		return sqrt(fabs(x));
	else if (x <= 1.0 + EPS)
		return x / (1.0 + x) - 2.0 * x;
	else
		return fabs(3.0 - x) / (1.0 + x);
}

/*
 * Табулирует выбранную функцию на заданном промежутке.
 * pf - указатель на функцию; xmin, xmax, dx - границы и шаг;
 * type - вид промежутка (1..4); pmas_x, pmas_y - динамические массивы.
 * Возвращает количество вычисленных точек.
 */
int calc_tab(TFun pf, double xmin, double xmax, double dx, int type, double *pmas_x, double *pmas_y)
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
		if (fabs(x) < EPS)
			x = 0.0;
		pmas_x[n] = x;
		pmas_y[n] = pf(x);
		n++;
		x = x_start + n * dx;
	}
	return n;
}

/*
 * Вычисляет значения выбранной функции для готового массива X.
 * pf - указатель на функцию; pmas_x, pmas_y - массивы; n - число элементов.
 * Возвращает количество точек, входящих в ОДЗ.
 */
int calc_mas(TFun pf, double *pmas_x, double *pmas_y, int n)
{
	int i;
	int k = 0;

	for (i = 0; i < n; i++) {
		pmas_y[i] = pf(pmas_x[i]);
		if (pf != func_y || fabs(pmas_x[i]) >= EPS)
			k++;
	}
	return k;
}

/*
 * Находит минимальное значение функции среди точек ОДЗ.
 * pf - указатель на функцию; pmas_x, pmas_y - массивы; n - число элементов.
 * Возвращает минимальное значение ymin.
 */
double find_min(TFun pf, double *pmas_x, double *pmas_y, int n)
{
	int i;
	int found = 0;
	double ymin = 0.0;

	for (i = 0; i < n; i++) {
		if (pf == func_y && fabs(pmas_x[i]) < EPS)
			continue;
		if (!found || pmas_y[i] < ymin) {
			ymin = pmas_y[i];
			found = 1;
		}
	}
	return ymin;
}

/*
 * Находит максимальное значение функции среди точек ОДЗ.
 * pf - указатель на функцию; pmas_x, pmas_y - массивы; n - число элементов.
 * Возвращает максимальное значение ymax.
 */
double find_max(TFun pf, double *pmas_x, double *pmas_y, int n)
{
	int i;
	int found = 0;
	double ymax = 0.0;

	for (i = 0; i < n; i++) {
		if (pf == func_y && fabs(pmas_x[i]) < EPS)
			continue;
		if (!found || pmas_y[i] > ymax) {
			ymax = pmas_y[i];
			found = 1;
		}
	}
	return ymax;
}

/*
 * Считывает вещественные значения аргумента X из текстового файла.
 * pfname - имя файла; pmas_x - массив аргументов; max_n - предел чтения.
 * Возвращает количество считанных чисел или -1 при ошибке открытия файла.
 */
int read_file_x(char *pfname, double *pmas_x, int max_n)
{
	FILE *pfile;
	int n = 0;

	pfile = fopen(pfname, "r");
	if (!pfile)
		return -1;

	while (n < max_n && fscanf(pfile, "%lf", &pmas_x[n]) == 1)
		n++;

	fclose(pfile);
	return n;
}

/*
 * Сохраняет таблицу значений функции в текстовый файл.
 * pfname - имя файла; pf - указатель на функцию; pmas_x, pmas_y - массивы; n - размер.
 * Возвращает количество записанных строк или -1 при ошибке открытия файла.
 */
int save_tab_file(char *pfname, TFun pf, double *pmas_x, double *pmas_y, int n)
{
	FILE *pfile;
	int i;

	pfile = fopen(pfname, "w");
	if (!pfile)
		return -1;

	fprintf(pfile, "+------------+---------------+\n");
	if (pf == func_y)
		fprintf(pfile, "|     X      |     Y(x)      |\n");
	else
		fprintf(pfile, "|     X      |     V(x)      |\n");
	fprintf(pfile, "+------------+---------------+\n");

	for (i = 0; i < n; i++) {
		if (pf == func_y && fabs(pmas_x[i]) < EPS)
			fprintf(pfile, "| %10.4lf |    вне ОДЗ    |\n", pmas_x[i]);
		else
			fprintf(pfile, "| %10.4lf | %13.4lf |\n", pmas_x[i], pmas_y[i]);
	}
	fprintf(pfile, "+------------+---------------+\n");

	fclose(pfile);
	return n;
}

/*
 * Выполняет линейный поиск аргумента X по заданному значению функции.
 * pf - указатель на функцию; pmas_x, pmas_y - массивы; n - размер;
 * y_find - искомое значение функции; tol - допустимая точность.
 * Возвращает индекс найденной точки или -1, если точка не найдена.
 */
int search_x(TFun pf, double *pmas_x, double *pmas_y, int n, double y_find, double tol)
{
	int i;

	for (i = 0; i < n; i++) {
		if (pf == func_y && fabs(pmas_x[i]) < EPS)
			continue;
		if (fabs(pmas_y[i] - y_find) <= tol)
			return i;
	}
	return -1;
}

/*
 * Подсчитывает количество целых элементов, кратных 5 и не кратных 7.
 * pmas_int - массив целых чисел; n - число элементов.
 * Возвращает количество подходящих элементов.
 */
int count_task3(int *pmas_int, int n)
{
	int i;
	int kol = 0;

	for (i = 0; i < n; i++) {
		if (pmas_int[i] % DIV_YES == 0 && pmas_int[i] % DIV_NO != 0)
			kol++;
	}
	return kol;
}

/*
 * Вычисляет сумму целых элементов, кратных 5 и не кратных 7.
 * pmas_int - массив целых чисел; n - число элементов.
 * Возвращает сумму подходящих элементов.
 */
int sum_task3(int *pmas_int, int n)
{
	int i;
	int sum = 0;

	for (i = 0; i < n; i++) {
		if (pmas_int[i] % DIV_YES == 0 && pmas_int[i] % DIV_NO != 0)
			sum += pmas_int[i];
	}
	return sum;
}
