#include "doters.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cstring>

using namespace std;

const string MINSK = "Minsk";
const string MINSK_RU = "Минск";

int getMark(const Abit& student, int index) {
    switch (student.marks_type) {
        case 'a':
            return student.marks.marks_array[index];
        case 's':
            if (index == 0) return student.marks.subjects.math;
            if (index == 1) return student.marks.subjects.physics;
            if (index == 2) return student.marks.subjects.language;
            break;
        case 'o':
            if (index == 0) return student.marks.order.first;
            if (index == 1) return student.marks.order.second;
            if (index == 2) return student.marks.order.third;
            break;
    }
    return 0;
}

double calculateAverage(Abit& student) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        sum += getMark(student, i);
    }
    return sum / 3.0;
}

bool isFromMinsk(const string& address) {
    return (address == MINSK) || (address == MINSK_RU);
}

int inputInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число.\n";
        }
        else if (value < minVal || value > maxVal) {
            cout << "Ошибка! Число должно быть от " << minVal << " до " << maxVal << ".\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore();
            return value;
        }
    }
}


void inputMarks(Abit& student) {
    cout << "\nВыберите способ ввода оценок:\n";
    cout << "a - как массив [0], [1], [2]\n";
    cout << "s - по названиям предметов (математика, физика, язык)\n";
    cout << "o - по порядку (первая, вторая, третья)\n";
    
    char type;
    while (true) {
        cout << "Ваш выбор (a/s/o): ";
        cin >> type;
        cin.ignore();
        
        if (type == 'a' || type == 's' || type == 'o' ||
            type == 'A' || type == 'S' || type == 'O') {
            student.marks_type = tolower(type);
            break;
        }
        cout << "Ошибка! Введите 'a', 's' или 'o'.\n";
    }
    
    switch (student.marks_type) {
        case 'a':
            cout << "Введите оценки как элементы массива:\n";
            student.marks.marks_array[0] = inputInt("Оценка [0] (0-10): ", 0, 10);
            student.marks.marks_array[1] = inputInt("Оценка [1] (0-10): ", 0, 10);
            student.marks.marks_array[2] = inputInt("Оценка [2] (0-10): ", 0, 10);
            break;
            
        case 's':
            cout << "Введите оценки по предметам:\n";
            student.marks.subjects.math = inputInt("Математика (0-10): ", 0, 10);
            student.marks.subjects.physics = inputInt("Физика (0-10): ", 0, 10);
            student.marks.subjects.language = inputInt("Язык (0-10): ", 0, 10);
            break;
            
        case 'o':
            cout << "Введите оценки по порядку:\n";
            student.marks.order.first = inputInt("Первая оценка (0-10): ", 0, 10);
            student.marks.order.second = inputInt("Вторая оценка (0-10): ", 0, 10);
            student.marks.order.third = inputInt("Третья оценка (0-10): ", 0, 10);
            break;
    }
    
    student.average = calculateAverage(student);
}

void inputStudent(Abit& student) {
    cout << "Фамилия: ";
    getline(cin, student.surname);
    cout << "Имя: ";
    getline(cin, student.name);
    cout << "Отчество: ";
    getline(cin, student.patronymic);
    cout << "Адрес: ";
    getline(cin, student.address);
    
    inputMarks(student);
}

Abit* createArrayFixed(int& size) {
    size = inputInt("Введите количество абитуриентов: ", 1, 100);
    Abit* arr = new Abit[size];
    
    for (int i = 0; i < size; i++) {
        cout << "\n--- Абитуриент " << i + 1 << " ---\n";
        inputStudent(arr[i]);
    }
    return arr;
}

Abit* createArrayUntilMarker(int& size, const string& stopCity) {
    size = 0;
    Abit* arr = nullptr;
    
    cout << "Вводите абитуриентов. Для остановки введите город: " << stopCity << "\n";
    
    while (true) {
        Abit* newArr = new Abit[size + 1];
        
        for (int i = 0; i < size; i++) {
            newArr[i] = arr[i];
        }
        
        cout << "\n--- Абитуриент " << size + 1 << " ---\n";
        inputStudent(newArr[size]);
        
        if (newArr[size].address == stopCity) {
            cout << "Обнаружен город-стоп. Ввод завершен.\n";
            delete[] newArr;
            break;
        }
        
        if (arr != nullptr) delete[] arr;
        arr = newArr;
        size++;
        
        cout << "Продолжить? (y/n): ";
        char choice;
        cin >> choice;
        cin.ignore();
        if (choice == 'n' || choice == 'N') break;
    }
    
    return arr;
}

Abit* createArrayWithDialog(int& size) {
    size = 0;
    Abit* arr = nullptr;
    
    cout << "Ввод абитуриентов с диалогом о продолжении:\n";
    
    do {
        Abit* newArr = new Abit[size + 1];
        
        for (int i = 0; i < size; i++) {
            newArr[i] = arr[i];
        }
        
        cout << "\n--- Абитуриент " << size + 1 << " ---\n";
        inputStudent(newArr[size]);
        
        if (arr != nullptr) delete[] arr;
        arr = newArr;
        size++;
        
        char choice;
        cout << "Добавить еще одного абитуриента? (y/n): ";
        cin >> choice;
        cin.ignore();
        if (choice == 'n' || choice == 'N') break;
        
    } while (true);
    
    return arr;
}

void displayArray(const Abit* arr, int size) {
    if (!arr || size == 0) {
        cout << "Массив пуст!\n";
        return;
    }
    
    cout << "\n=== СПИСОК АБИТУРИЕНТОВ ===\n";
    cout << left 
         << setw(15) << "Фамилия"
         << setw(15) << "Имя"
         << setw(15) << "Отчество"
         << setw(15) << "Адрес"
         << setw(8) << "Оц1"
         << setw(8) << "Оц2"
         << setw(8) << "Оц3"
         << setw(10) << "Средний"
         << "\n";
    
    cout << string(94, '-') << "\n";
    
    for (int i = 0; i < size; i++) {
        cout << left 
             << setw(15) << arr[i].surname
             << setw(15) << arr[i].name
             << setw(15) << arr[i].patronymic
             << setw(15) << arr[i].address;
        
        for (int j = 0; j < 3; j++) {
            cout << setw(8) << getMark(arr[i], j);
        }
        
        cout << setw(10) << fixed << setprecision(2) << arr[i].average << "\n";
    }
    
    cout << "\nВсего абитуриентов: " << size << "\n";
}

void addToArray(Abit*& arr, int& size, int addCount) {
    if (addCount <= 0) return;
    
    Abit* newArr = new Abit[size + addCount];
    
    for (int i = 0; i < size; i++) {
        newArr[i] = arr[i];
    }
    
    for (int i = 0; i < addCount; i++) {
        cout << "\n--- Новый абитуриент " << i + 1 << " ---\n";
        inputStudent(newArr[size + i]);
    }
    
    delete[] arr;
    arr = newArr;
    size += addCount;
    
    cout << "Добавлено " << addCount << " абитуриентов.\n";
}

void searchByAddress(const Abit* arr, int size, const string& address) {
    bool found = false;
    
    cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ПО АДРЕСУ: " << address << " ===\n";
    
    for (int i = 0; i < size; i++) {
        if (arr[i].address == address) {
            if (!found) {
                cout << left 
                     << setw(15) << "Фамилия"
                     << setw(15) << "Имя"
                     << setw(15) << "Отчество"
                     << setw(10) << "Средний"
                     << "\n";
                cout << string(55, '-') << "\n";
                found = true;
            }
            
            cout << left 
                 << setw(15) << arr[i].surname
                 << setw(15) << arr[i].name
                 << setw(15) << arr[i].patronymic
                 << setw(10) << fixed << setprecision(2) << arr[i].average
                 << "\n";
        }
    }
    
    if (!found) {
        cout << "Абитуриенты с адресом '" << address << "' не найдены.\n";
    }
}

void searchBySurname(const Abit* arr, int size, const string& surname) {
    bool found = false;
    
    cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ПО ФАМИЛИИ: " << surname << " ===\n";
    
    for (int i = 0; i < size; i++) {
        if (arr[i].surname == surname) {
            if (!found) {
                cout << left 
                     << setw(15) << "Имя"
                     << setw(15) << "Отчество"
                     << setw(15) << "Адрес"
                     << setw(8) << "Оц1"
                     << setw(8) << "Оц2"
                     << setw(8) << "Оц3"
                     << setw(10) << "Средний"
                     << "\n";
                cout << string(89, '-') << "\n";
                found = true;
            }
            
            cout << left 
                 << setw(15) << arr[i].name
                 << setw(15) << arr[i].patronymic
                 << setw(15) << arr[i].address;
            
            for (int j = 0; j < 3; j++) {
                cout << setw(8) << getMark(arr[i], j);
            }
            
            cout << setw(10) << fixed << setprecision(2) << arr[i].average << "\n";
        }
    }
    
    if (!found) {
        cout << "Абитуриенты с фамилией '" << surname << "' не найдены.\n";
    }
}

void deleteBySurname(Abit*& arr, int& size, const string& surname) {
    int deleteCount = 0;
    
    for (int i = 0; i < size; i++) {
        if (arr[i].surname == surname) {
            deleteCount++;
        }
    }
    
    if (deleteCount == 0) {
        cout << "Абитуриенты с фамилией '" << surname << "' не найдены.\n";
        return;
    }
    
    Abit* newArr = new Abit[size - deleteCount];
    int newIndex = 0;
    
    for (int i = 0; i < size; i++) {
        if (arr[i].surname != surname) {
            newArr[newIndex++] = arr[i];
        }
    }
    
    delete[] arr;
    arr = newArr;
    size -= deleteCount;
    
    cout << "Удалено " << deleteCount << " абитуриентов.\n";
}

void updateStudent(Abit* arr, int size, const string& surname) {
    bool found = false;
    
    for (int i = 0; i < size; i++) {
        if (arr[i].surname == surname) {
            found = true;
            cout << "\nНайден абитуриент:\n";
            cout << "Фамилия: " << arr[i].surname << "\n";
            cout << "Имя: " << arr[i].name << "\n";
            cout << "Отчество: " << arr[i].patronymic << "\n";
            cout << "Адрес: " << arr[i].address << "\n";
            
            cout << "\nВведите новые данные:\n";
            cout << "Новое имя (Enter - оставить '" << arr[i].name << "'): ";
            string newName;
            getline(cin, newName);
            if (!newName.empty()) arr[i].name = newName;
            
            cout << "Новое отчество (Enter - оставить '" << arr[i].patronymic << "'): ";
            string newPatr;
            getline(cin, newPatr);
            if (!newPatr.empty()) arr[i].patronymic = newPatr;
            
            cout << "Новый адрес (Enter - оставить '" << arr[i].address << "'): ";
            string newAddr;
            getline(cin, newAddr);
            if (!newAddr.empty()) arr[i].address = newAddr;
            
            cout << "Изменить оценки? (y/n): ";
            char choice;
            cin >> choice;
            cin.ignore();
            
            if (choice == 'y' || choice == 'Y') {
                inputMarks(arr[i]);
            }
            
            cout << "Данные обновлены.\n";
            break;
        }
    }
    
    if (!found) {
        cout << "Абитуриент с фамилией '" << surname << "' не найден.\n";
    }
}

void quickSortByAverage(Abit* arr, int left, int right) {
    if (left >= right) return;
    
    int i = left, j = right;
    double pivot = arr[(left + right) / 2].average;
    
    while (i <= j) {
        while (arr[i].average > pivot) i++;
        while (arr[j].average < pivot) j--;
        if (i <= j) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    
    quickSortByAverage(arr, left, j);
    quickSortByAverage(arr, i, right);
}

void quickSortBySurname(Abit* arr, int left, int right) {
    if (left >= right) return;
    
    int i = left, j = right;
    string pivot = arr[(left + right) / 2].surname;
    
    while (i <= j) {
        while (arr[i].surname < pivot) i++;
        while (arr[j].surname > pivot) j--;
        if (i <= j) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    
    quickSortBySurname(arr, left, j);
    quickSortBySurname(arr, i, right);
}

void sortByName(Abit* arr, int size) {
    if (size <= 1) return;
    quickSortBySurname(arr, 0, size - 1);
}

void saveToFileSafe(const Abit* arr, int size, const string& filename) {
    ofstream file(filename, ios::binary);
    if (!file) {
        cout << "Ошибка открытия файла!\n";
        return;
    }
    
    file.write((char*)&size, sizeof(size));
    
    for (int i = 0; i < size; i++) {
        int len = arr[i].surname.length();
        file.write((char*)&len, sizeof(len));
        file.write(arr[i].surname.c_str(), len);
        
        len = arr[i].name.length();
        file.write((char*)&len, sizeof(len));
        file.write(arr[i].name.c_str(), len);

        len = arr[i].patronymic.length();
        file.write((char*)&len, sizeof(len));
        file.write(arr[i].patronymic.c_str(), len);
        

        len = arr[i].address.length();
        file.write((char*)&len, sizeof(len));
        file.write(arr[i].address.c_str(), len);

        file.write((char*)&arr[i].marks, sizeof(arr[i].marks));
        file.write((char*)&arr[i].marks_type, sizeof(arr[i].marks_type));
        file.write((char*)&arr[i].average, sizeof(arr[i].average));
    }
    
    file.close();
    cout << "Данные сохранены безопасно.\n";
}

void loadFromFileSafe(Abit*& arr, int& size, const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "Ошибка открытия файла!\n";
        return;
    }
    
    if (arr != nullptr) delete[] arr;
    
    file.read((char*)&size, sizeof(size));
    
    if (size < 0 || size > 10000) {
        cout << "Некорректный размер файла!\n";
        size = 0;
        arr = nullptr;
        return;
    }
    
    arr = new Abit[size];
    
    for (int i = 0; i < size; i++) {
        int len;
        char buffer[256]; 
        
        file.read((char*)&len, sizeof(len));
        file.read(buffer, len);
        buffer[len] = '\0';
        arr[i].surname = buffer;
        
        file.read((char*)&len, sizeof(len));
        file.read(buffer, len);
        buffer[len] = '\0';
        arr[i].name = buffer;
        
        file.read((char*)&len, sizeof(len));
        file.read(buffer, len);
        buffer[len] = '\0';
        arr[i].patronymic = buffer;
        
        file.read((char*)&len, sizeof(len));
        file.read(buffer, len);
        buffer[len] = '\0';
        arr[i].address = buffer;
        
        file.read((char*)&arr[i].marks, sizeof(arr[i].marks));
        file.read((char*)&arr[i].marks_type, sizeof(arr[i].marks_type));
        file.read((char*)&arr[i].average, sizeof(arr[i].average));
    }
    
    file.close();
    cout << "Данные загружены безопасно.\n";
}

void updateInFile(const string& filename, int index, const Abit& student) {
    fstream file(filename, ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "Ошибка открытия файла!\n";
        return;
    }
    
    int fileSize;
    file.read((char*)&fileSize, sizeof(fileSize));
    
    if (index < 0 || index >= fileSize) {
        cout << "Неверный индекс!\n";
        file.close();
        return;
    }
    
    streampos pos = sizeof(int) + index * sizeof(Abit);
    file.seekp(pos);

    file.write((char*)&student, sizeof(Abit));
    file.close();
    
    cout << "Запись #" << index << " обновлена в файле.\n";
}