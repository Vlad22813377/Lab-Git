#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
using namespace std;

bool correctInputData(double a, double b, double h, int n) {
    return (a <= b && h > 0 && n > 0);
}

double calcProd(int n) {
    double p = 1;
    for (int i = 0; i <= n - 1; i++) {
        p *= (i * i * i + i);
    }
    return p;
}

double calcSum(double x, int n, bool& error) {
    double s = 0;
    error = false;
    for (int i = 0; i <= n - 1; i++) {
        for (int j = 0; j <= n - 1; j++) {
            if (i + j == 0) {
                error = true;
                continue;
            }
            else {
                s += (x / (i + j));
            }
        }
    }
    return s;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    double a, b, h, x, min = 0, max = 0;
    int n;
    bool isFirstValue = true;
    cout << "Введіть a: ";
    cin >> a;
    cout << "Введіть b: ";
    cin >> b;
    cout << "Введіть n: ";
    cin >> n;
    cout << "Введіть h: ";
    cin >> h;

    if (correctInputData(a, b, h, n)) {
        string write_in;
        cout << "Записати результати у файл? Файл збережться до папки застосунку. yes (+) / no (any symbol)" << endl;
        cin >> write_in;
        bool choice = false;
        ofstream fout;

        if (write_in == "+") {
            choice = true;
            string fileName;
            cout << "Введіть бажане ім'я файлу: " << endl;
            cin >> fileName;
            fout.open(fileName + ".txt");
            if (!fout.is_open()) {
                cout << "Не вдалося відкрити/створити файл." << endl;
            }
        }

        for (x = a; x <= b; x += h) {
            double currentResult = 0;
            if (x <= 0) {
                currentResult = calcProd(n);
                cout << "y = " << currentResult << "; x = " << x << "." << endl;
                if (choice == true) {
                    fout << "y = " << currentResult << "; x = " << x << "." << endl;
                }
            }
            else {
                bool error = false;
                currentResult = calcSum(x, n, error);
                if (error == true) {
                    cout << "Error: x/0, ";
                    if (choice == true) {
                        fout << "Error: x/0, ";
                    }
                }
                cout << "y = " << currentResult << "; x = " << x << "." << endl;
                if (choice == true) {
                    fout << "y = " << currentResult << "; x = " << x << "." << endl;
                }
            }

            if (isFirstValue) {
                min = max = currentResult;
                isFirstValue = false;
            }
            else {
                if (currentResult < min) min = currentResult;
                if (currentResult > max) max = currentResult;
            }
        }

        cout << "Мінімальне значення функції: " << min << endl;
        cout << "Максимальне значення функції: " << max << endl;
        if (choice) {
            fout << "Мінімальне значення функції: " << min << endl;
            fout << "Максимальне значення функції: " << max << endl;
            fout.close();
        }
        return 0;
    }
    else {
        cout << "Error: a > b або h =< 0 або n =< 0" << endl;
    }
}