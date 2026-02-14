#include <iostream>
#include <vector>
#include <set>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <random>
using namespace std;


class HashTable {
private:
    vector<int> table;     // массив для хеш-таблицы
    int size;              // число ячеек
    int numberOfSteps;     // счётчик проб
    int elementsCount;     // число элементов

public:
    // Конструктор
    HashTable(int s) {
        size = s;
        table.assign(size, -1); // -1 — пустая ячейка
        numberOfSteps = 0;
        elementsCount = 0;
    }

    // Хеш-функция: сумма цифр числа mod size
    int hashFunction(int key) const {
        int sum = 0;
        while (key > 0) {
            sum += key % 10;
            key /= 10;
        }
        return sum % size;
    }

    // Вставка с квадратичным пробированием
    void insert(int key) {
        int hash = hashFunction(key);
        int i = 0;
        int newIndex = hash;

        while (table[newIndex] != -1 && table[newIndex] != 0) {
            numberOfSteps++;
            i++;
            newIndex = (hash + i * i) % size;

            if (i >= size) {
                cout << "Ошибка: таблица переполнена!\n";
                return;
            }
        }

        table[newIndex] = key;
        numberOfSteps++;
        elementsCount++;
    }

    // Поиск элемента
    int search(int key) const {
        int hash = hashFunction(key);
        int i = 0;
        int newIndex = hash;

        while (table[newIndex] != -1) {
            if (table[newIndex] == key) return newIndex;

            i++;
            newIndex = (hash + i * i) % size;

            if (i >= size) break;
        }
        return -1;
    }

    // Удаление элемента
    void remove(int key) {
        int index = search(key);

        if (index == -1) {
            cout << "Элемент не найден.\n";
            return;
        }

        table[index] = 0;   // пометка "удалено"
        elementsCount--;
        cout << "Элемент " << key << " удален с индекса " << index << ".\n";
    }

    // Замена элемента с проверкой на существование нового ключа
    void replace(int oldKey, int newKey) {
        int oldIndex = search(oldKey);
        int newIndex = search(newKey);

        // 1. Старый не найден и новый уже существует
        if (oldIndex == -1 && newIndex != -1) {
            cout << "Старый элемент не найден. Новый элемент уже существует на индексе "
                << newIndex << ".\n";
            return;
        }

        // 2. Старый не найден, нового нет
        if (oldIndex == -1 && newIndex == -1) {
            cout << "Старый элемент не найден.\n";
            return;
        }

        // 3. Старый найден, но новый уже есть, то замену нельзя делать
        if (oldIndex != -1 && newIndex != -1) {
            cout << "Элемент " << newKey << " уже существует в таблице на индексе "
                << newIndex << ". Замена не выполнена.\n";
            return;
        }

        // 4. Старый найден, нового нет, выполняем замену
        remove(oldKey);
        insert(newKey);
        newIndex = search(newKey);

        cout << "Элемент "<< newKey <<" добавлен в индексе " << newIndex << ".\n";
    }

    // Вывод таблицы
    void display() const {
        const int columns = 11;
        cout << endl;
        for (int i = 0; i < size; i += columns) {
            for (int j = i; j < i + columns && j < size; j++)
                cout << setw(8) << j;
            cout << endl;

            for (int j = i; j < i + columns && j < size; j++) {
                if (table[j] == -1)
                    cout << setw(8) << " ";
                else if (table[j] == 0)
                    cout << setw(8) << "X";  // удалённая ячейка
                else
                    cout << setw(8) << table[j];
            }

            cout << endl << endl;
        }
    }

    // Анализ таблицы
    void analyze() const {
        int filled = 0;
        for (int i = 0; i < size; i++)
            if (table[i] != -1 && table[i] != 0)
                filled++;

        double fillFactor = (double)filled / size;
        double averageSteps = (elementsCount == 0) ? 0 : (double)numberOfSteps / elementsCount;

        cout << "Анализ хеш-таблицы:\n";
        cout << " Размер таблицы: " << size << endl;
        cout << " Количество элементов: " << elementsCount << endl;
        cout << " Коэффициент заполнения: " << fixed << setprecision(6) << fillFactor << endl;
        cout << " Среднее число проб при вставке: " << fixed << setprecision(5) << averageSteps << endl;
    }

    // Очистка таблицы
    void clear() {
        fill(table.begin(), table.end(), -1);
        numberOfSteps = 0;
        elementsCount = 0;
    }
};


// Генерация уникальных четырёхзначных чисел
vector<int> generateUniqueNumbers(int count) {
    set<int> uniqueNumbers;
    srand(time(0));

    while ((int)uniqueNumbers.size() < count) {
        int num = 1000 + rand() % 9000;
        uniqueNumbers.insert(num);
    }

    vector<int> numbers(uniqueNumbers.begin(), uniqueNumbers.end());

    random_device rd;
    mt19937 g(rd());
    shuffle(numbers.begin(), numbers.end(), g);

    return numbers;
}


// Меню
void menu(HashTable& ht) {
    int choice;
    while (true) {
        cout << "\nМеню:\n"
            << "1. Добавить элемент вручную\n"
            << "2. Найти элемент\n"
            << "3. Удалить элемент\n"
            << "4. Заменить элемент\n"
            << "5. Сгенерировать N элементов\n"
            << "0. Выход\n"
            << "Выберите действие: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Выход из программы.\n";
            break;
        }

        switch (choice) {

        case 1: { // Добавление вручную
            int key;
            cout << "Введите значение: ";
            cin >> key;

            int index = ht.search(key);

            if (index != -1) {
                cout << "Элемент уже существует в индексе " << index << ".\n";
            }
            else {
                ht.insert(key);
                index = ht.search(key);
                cout << "Элемент добавлен в индекс " << index << ".\n";
            }
            break;
        }

        case 2: { // Поиск
            int key;
            cout << "Введите значение для поиска: ";
            cin >> key;

            int index = ht.search(key);
            if (index == -1)
                cout << "Элемент не найден.\n";
            else
                cout << "Элемент найден в индексе " << index << ".\n";
            break;
        }

        case 3: { // Удаление
            int key;
            cout << "Введите значение для удаления: ";
            cin >> key;
            ht.remove(key);
            break;
        }

        case 4: { // Замена
            int oldKey, newKey;
            cout << "Введите заменяемое значение: ";
            cin >> oldKey;

            cout << "Введите новое значение: ";
            cin >> newKey;

            ht.replace(oldKey, newKey);
            break;
        }

        case 5: { // Генерация N новых элементов
            int n;
            cout << "Сколько элементов сгенерировать? ";
            cin >> n;

            vector<int> gen = generateUniqueNumbers(n);

            cout << "\nСгенерировано " << n << " элементов:\n";

            for (int num : gen) {
                cout << num << " ";
                int index = ht.search(num);

                if (index == -1) {
                    ht.insert(num);
                    index = ht.search(num);
                    cout << "(добавлен в " << index << ")";
                }
                else {
                    cout << "(уже есть в " << index << ")";
                }

                cout << "\n";
            }

            cout << endl;
            break;
        }

        default:
            cout << "Неверный выбор.\n";
        }

        ht.display();
        ht.analyze();
    }
}


int main() {
    setlocale(LC_ALL, "Russian");

    int m = 55;
    int t = static_cast<int>(1.5 * m);

    HashTable ht(t);

    vector<int> numbers = generateUniqueNumbers(m);

    cout << "\nСгенерированная последовательность:\n";
    int count = 0;

    for (int num : numbers) {
        cout << num << " ";
        ht.insert(num);
        count++;
        if (count % 10 == 0) cout << endl;
    }

    cout << endl;

    ht.display();
    ht.analyze();

    menu(ht);

    cout << "\nРабота завершена.\n";
    return 0;
}
