#include <iostream>
#include <string>
#include "translator.h"
using std::cout;
using std::cin;
using std::endl;

int main()
{
    setlocale(LC_ALL, "Russian");
    std::string in;
    while (true) {
        cout << "Введите выражение (или exit для выхода): ";
        std::getline(cin, in);
        if (in.empty() || in == "exit") break;

        try {
            TTranslator f(in.c_str());
            int brackets[MaxLength];
            int errors = f.formulaChecker(brackets, MaxLength);
            cout << "Ошибок скобок: " << errors << endl;
            if (errors > 0) {
                cout << "Позиции ошибочных скобок: ";
                for (size_t i = 0; i < errors; ++i)
                    cout << brackets[i] << " ";
                cout << "\nПеревод и вычисление невозможны" << "\n\n";
                continue;
            }
            f.formulaConverter();
            cout << "Постфиксная форма: " << f.getPostfix() << endl;

            double res = f.formulaCalculator();
            cout << "Результат " << res << "\n\n";
        }
        catch (const std::exception& e) {
            cout << "Результат " << e.what() << "\n\n";
        }
    }
    return 0;
}