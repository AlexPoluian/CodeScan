
#include <iostream>
#include <string>
#include <fstream>
#include <windows.h>
#include <filesystem>
#include <iomanip>
using namespace std;
namespace fs = std::filesystem;

void ChangeColor(int color) {
    HANDLE Colors = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(Colors, color);
}


bool BadFunctionDetect(string line, string FuncType) {
    char prefixes[] = {' ', '\t', '(', '.', ',', '=', '>', '!', '&', '*', '{', '[', ':'};

    size_t i = line.find(FuncType);

    while (i != string::npos) {
        bool validPrefix = true;

        if (i != 0) {
            int j = 0;

            while (j < sizeof(prefixes) / sizeof(prefixes[0])) {
                if (line[i - 1] == prefixes[j]) {
                    break;
                }
                j++;
            }

            if (j == sizeof(prefixes) / sizeof(prefixes[0])) {
                validPrefix = false;
            }
        }

        size_t end = i + FuncType.length();

        while (end < line.length() &&
            (line[end] == ' ' || line[end] == '\t')) {
            end++;
        }

        if (validPrefix && end < line.length() && line[end] == '(') {
            return true;
        }

        i = line.find(FuncType, i + FuncType.length());
    }

    return false;
}




int IsScriptGood() {
    bool fileFound = false;

    for (const auto& entry : fs::directory_iterator(".")) {
        if (entry.path().extension() == ".cpp" && entry.path().filename() != "main.cpp") {
            fileFound = true;

            ifstream file(entry.path());

            if (!file.is_open()) {
                cout << "Не получилось открыть файл" << endl;
                continue;
            }

            string line;
            int k = 0;

            bool hasSprintf = false;
            bool hasSnprintf = false;
            bool hasStrcpy = false;
            bool hasStrncpy = false;
            bool hasGets = false;
            bool hasFgets = false;

            int checksumbad = 0;
            int checksumgood = 0;

            cout << "\n======== Анализ файла: " << entry.path().filename().string() << " ========" << endl;
            cout << " " << endl;

            ChangeColor(14);
            cout << "-------- Найденные функции --------" << endl;
            ChangeColor(7);

            while (getline(file, line)) {
                k += 1;

                if (BadFunctionDetect(line, "strcpy")) {
                    hasStrcpy = true;
                    checksumbad += 1;

                    cout << "Строка " << k << ": найдена функция ";
                    ChangeColor(12);
                    cout << "strcpy";
                    ChangeColor(7);
                    cout << endl;
                }

                if (BadFunctionDetect(line, "strncpy")) {
                    checksumgood += 1;
                    hasStrncpy = true;
                }

                if (BadFunctionDetect(line, "sprintf")) {
                    hasSprintf = true;
                    checksumbad += 1;

                    cout << "Строка " << k << ": найдена функция ";
                    ChangeColor(12);
                    cout << "sprintf";
                    ChangeColor(7);
                    cout << endl;
                }

                if (BadFunctionDetect(line, "snprintf")) {
                    checksumgood += 1;
                    hasSnprintf = true;
                }

                if (BadFunctionDetect(line, "gets")) {
                    hasGets = true;
                    checksumbad += 1;

                    cout << "Строка " << k << ": найдена функция ";
                    ChangeColor(12);
                    cout << "gets";
                    ChangeColor(7);
                    cout << endl;
                }

                if (BadFunctionDetect(line, "fgets")) {
                    checksumgood += 1;
                    hasFgets = true;
                }
            }

            cout << "-------- Общий итог --------" << endl;

            if (checksumbad + checksumgood == 0) {
                cout << "Указанных функций не найдено" << endl;
            }
            else {
                if (checksumbad > 0) {
                    ChangeColor(12);
                    cout << checksumbad;
                    ChangeColor(7);
                }
                else {
                    cout << checksumbad;
                }

                cout << " потенциально опасных вызовов найдено" << endl;

                if (checksumgood > 0) {
                    ChangeColor(10);
                    cout << checksumgood;
                    ChangeColor(7);
                }
                else {
                    cout << checksumgood;
                }

                cout << " вызовов альтернатив найдено" << endl;
            }

            if (checksumbad + checksumgood > 0) {
                double DangerScore = (static_cast<double>(checksumbad) /
                    (checksumbad + checksumgood)) * 10;

                cout << fixed << setprecision(1);

                if (DangerScore < 3) {
                    ChangeColor(10);
                    cout << DangerScore;
                    ChangeColor(7);
                    cout << "/10";

                    ChangeColor(10);
                    cout << " - низкий";
                    ChangeColor(7);
                    cout << " уровень уязвимости" << endl;
                }
                else if (DangerScore < 7) {
                    ChangeColor(11);
                    cout << DangerScore;
                    ChangeColor(7);
                    cout << "/10";

                    ChangeColor(11);
                    cout << " - средний";
                    ChangeColor(7);
                    cout << " уровень уязвимости" << endl;
                }
                else {
                    ChangeColor(12);
                    cout << DangerScore;
                    ChangeColor(7);
                    cout << "/10";

                    ChangeColor(12);
                    cout << " - критический";
                    ChangeColor(7);
                    cout << " уровень уязвимости" << endl;
                }
            }
            else {
                cout << "Оценка не требуется: функции не обнаружены." << endl;
            }

            cout << defaultfloat;

            ChangeColor(12);
            cout << "-------- Рекомендации --------" << endl;
            ChangeColor(7);

            if (hasSprintf && !hasSnprintf) {
                ChangeColor(12);
                cout << "sprintf";
                ChangeColor(7);
                cout << " обнаружен, рекомендуется использовать ";

                ChangeColor(10);
                cout << "snprintf" << endl;
                ChangeColor(7);
            }

            if (hasStrcpy && !hasStrncpy) {
                ChangeColor(12);
                cout << "strcpy";
                ChangeColor(7);
                cout << " обнаружен, рекомендуется использовать ";

                ChangeColor(10);
                cout << "strncpy/string" << endl;
                ChangeColor(7);
            }

            if (hasGets && !hasFgets) {
                ChangeColor(12);
                cout << "gets";
                ChangeColor(7);
                cout << " обнаружен, рекомендуется использовать ";

                ChangeColor(10);
                cout << "fgets/getline" << endl;
                ChangeColor(7);
            }

            file.close();
        }
    }

    if (!fileFound) {
        cout << "В текущей папке не найдено файлов .cpp для анализа." << endl;
    }

    return 0;
}


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    IsScriptGood();

    return 0;
}
