#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // Бібліотека для гарного форматування таблиці

using namespace std;

// 1. Оголошуємо іменований тип даних (структуру)
struct Apartment {
    int number;          // Номер квартири
    string ownerName;    // ПІБ власника
    int residentsCount;  // Кількість мешканців
    double totalArea;    // Загальна площа (м2)
};

int main() {
    // Встановлюємо поріг для пільг (константа)
    const double AREA_NORM = 13.65;

    // 2. Створюємо реєстр квартир (одномірний масив структур)
    vector<Apartment> building = {
        {101, "Шевченко Т.Г.", 2, 45.5}, // 45.5 / 2 = 22.75 (Норма)
        {102, "Франко І.Я.",   4, 48.0}, // 48.0 / 4 = 12.0  (ПІЛЬГА!)
        {103, "Леся Українка", 1, 32.0}, // 32.0 / 1 = 32.0  (Норма)
        {104, "Стус В.С.",     5, 60.0}, // 60.0 / 5 = 12.0  (ПІЛЬГА!)
        {105, "Костенко Л.В.", 3, 50.0}  // 50.0 / 3 = 16.66 (Норма)
    };

    int privilegedCount = 0; // Лічильник пільговиків

    // Виводимо "шапку" таблиці
    cout << "-------------------------------------------------------------" << endl;
    cout << left << setw(10) << "Кв. №"
         << setw(20) << "Власник"
         << setw(10) << "Мешканців"
         << setw(10) << "Площа"
         << "Метрів/люд." << endl;
    cout << "-------------------------------------------------------------" << endl;

    // 3. Проходимо по масиву
    for (const auto& flat : building) {
        // Розрахунок площі на одну людину
        double areaPerPerson = 0.0;
        if (flat.residentsCount > 0) {
            areaPerPerson = flat.totalArea / flat.residentsCount;
        }

        // Вивід даних у таблицю
        cout << left << setw(10) << flat.number
             << setw(20) << flat.ownerName
             << setw(10) << flat.residentsCount
             << setw(10) << fixed << setprecision(2) << flat.totalArea
             << areaPerPerson << endl;

        // 4. Перевірка умови
        if (flat.residentsCount > 0 && areaPerPerson < AREA_NORM) {
            privilegedCount++;
        }
    }
    cout << "-------------------------------------------------------------" << endl;

    // Вивід результату
    cout << "Кількість квартир-пільговиків (< 13.65 м2 на особу): " << privilegedCount << endl;

    return 0;
}