#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

vector<int> solveAssignment(vector<vector<double>> cost, bool verbose = true) {
    int n = cost.size();
    vector<double> u(n + 1, 0), v(n + 1, 0);
    vector<int> p(n + 1, 0), way(n + 1, 0);

    if (verbose) {
        cout << "\n=== НАЧАЛО АЛГОРИТМА МАКА ===" << endl;
        cout << "Исходная матрица стоимостей:" << endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << setw(6) << cost[i][j] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }

    for (int i = 1; i <= n; i++) {
        if (verbose) {
            cout << "=== ИТЕРАЦИЯ " << i << " ===" << endl;
            cout << "Назначение для работника " << i << endl;
        }

        p[0] = i;
        int j0 = 0;
        vector<double> minv(n + 1, 1e9);
        vector<bool> used(n + 1, false);

        if (verbose) {
            cout << "Начальные значения:" << endl;
            cout << "u: ";
            for (int k = 1; k <= n; k++) cout << u[k] << " ";
            cout << endl;
            cout << "v: ";
            for (int k = 1; k <= n; k++) cout << v[k] << " ";
            cout << endl;
        }

        int step = 0;
        do {
            step++;
            if (verbose) {
                cout << "\n--- Шаг " << step << " ---" << endl;
            }

            used[j0] = true;
            int i0 = p[j0];
            double delta = 1e9;
            int j1 = 0;

            if (verbose) {
                cout << "j0 = " << j0 << ", i0 = " << i0 << endl;
            }

            for (int j = 1; j <= n; j++) {
                if (!used[j]) {
                    double cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
                    if (verbose && step == 1) {
                        cout << "c[" << i0 << "][" << j << "] - u[" << i0 << "] - v[" << j << "] = "
                            << cost[i0 - 1][j - 1] << " - " << u[i0] << " - " << v[j] << " = " << cur << endl;
                    }
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }

            if (verbose) {
                cout << "delta = " << delta << ", j1 = " << j1 << endl;
                cout << "minv: ";
                for (int j = 1; j <= n; j++) cout << minv[j] << " ";
                cout << endl;
            }

            for (int j = 0; j <= n; j++) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                    if (verbose) {
                        cout << "u[" << p[j] << "] += " << delta << " = " << u[p[j]] << endl;
                        cout << "v[" << j << "] -= " << delta << " = " << v[j] << endl;
                    }
                }
                else {
                    minv[j] -= delta;
                    if (verbose) {
                        cout << "minv[" << j << "] -= " << delta << " = " << minv[j] << endl;
                    }
                }
            }

            j0 = j1;
            if (verbose) {
                cout << "Новый j0 = " << j0 << endl;
            }
        } while (p[j0] != 0);

        if (verbose) {
            cout << "\nОбновление назначений:" << endl;
        }

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            if (verbose) {
                cout << "p[" << j0 << "] = p[" << j1 << "] = " << p[j0] << endl;
            }
            j0 = j1;
        } while (j0 != 0);

        if (verbose) {
            cout << "\nТекущие назначения: ";
            for (int j = 1; j <= n; j++) {
                if (p[j] != 0) {
                    cout << "p[" << j << "]=" << p[j] << " ";
                }
            }
            cout << endl;

            cout << "Текущие потенциалы:" << endl;
            cout << "u: ";
            for (int k = 1; k <= n; k++) cout << u[k] << " ";
            cout << endl;
            cout << "v: ";
            for (int k = 1; k <= n; k++) cout << v[k] << " ";
            cout << endl;
        }
    }

    vector<int> ans(n);
    for (int j = 1; j <= n; j++) {
        ans[p[j] - 1] = j - 1;
    }

    if (verbose) {
        cout << "\n=== ФИНАЛЬНЫЕ НАЗНАЧЕНИЯ ===" << endl;
        for (int j = 1; j <= n; j++) {
            cout << "Работник " << p[j] << " -> Задача " << j << endl;
        }
    }

    return ans;
}

int main() {
    setlocale(LC_ALL, "rus");
    int n;
    cout << "=== Решение задачи о назначениях методом Мака ===" << endl;
    cout << "Введите количество работников/задач: ";
    cin >> n;

    vector<vector<double>> cost(n, vector<double>(n));

    cout << "\nВведите матрицу стоимостей построчно:" << endl;
    cout << "Каждая строка - стоимости работы для всех работников" << endl;
    cout << "Пример формата для строки 1: 9 2 7" << endl;

    cin.ignore(); // Очистка буфера

    for (int i = 0; i < n; i++) {
        cout << "Строка " << i + 1 << " (стоимости работы " << i + 1 << " для всех работников): ";

        string line;
        getline(cin, line);
        stringstream ss(line);

        for (int j = 0; j < n; j++) {
            if (!(ss >> cost[i][j])) {
                cout << "Ошибка ввода! Пожалуйста, введите " << n << " чисел." << endl;
                j--; // Повторить ввод для этого элемента
                continue;
            }
        }
    }

    // Вывод введенной матрицы для проверки
    cout << "\nВведенная матрица стоимостей:" << endl;
    cout << "        ";
    for (int j = 0; j < n; j++) {
        cout << "P" << j + 1 << "\t";
    }
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << "Работа " << i + 1 << ":\t";
        for (int j = 0; j < n; j++) {
            cout << cost[i][j] << "\t";
        }
        cout << endl;
    }

    // Решение задачи с пошаговым выводом
    vector<int> assignment = solveAssignment(cost, true);

    // Вывод результата
    double total_cost = 0;
    cout << "\n=== ФИНАЛЬНЫЙ РЕЗУЛЬТАТ ===" << endl;
    cout << "Оптимальное распределение работ по работникам:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Работа " << i + 1 << " выполняется работником " << assignment[i] + 1;
        cout << " (стоимость: " << cost[i][assignment[i]] << ")" << endl;
        total_cost += cost[i][assignment[i]];
    }
    cout << "\nОбщая минимальная стоимость: " << total_cost << endl;

    return 0;
}