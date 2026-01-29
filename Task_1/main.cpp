#include "doters.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

using namespace std;

const string FILENAME = "students.dat";

void showMenu(Abit*& students, int& size) {
    int choice;
    bool arrayExists = false;
    
    do {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
        cout << "1. Создать новый массив\n";
        cout << "2. Просмотреть массив\n";
        cout << "3. Дополнить массив\n";
        cout << "4. Поиск абитуриентов\n";
        cout << "5. Удалить/Изменить абитуриента\n";
        cout << "6. Сортировка массива\n";
        cout << "7. Абитуриенты из Минска (основная задача)\n";
        cout << "8. Работа с файлами\n";
        cout << "9. Выход\n";
        cout << "Выберите действие: ";
        
        cin >> choice;
        cin.ignore();
        
        switch (choice) {
            case 1: { 
                cout << "\n=== СОЗДАНИЕ МАССИВА ===\n";
                cout << "1. Заданное количество\n";
                cout << "2. До города-стоп\n";
                cout << "3. С диалогом\n";
                int method = inputInt("Выберите метод: ", 1, 3);
                
                if (students != nullptr) {
                    delete[] students;
                    students = nullptr;
                }
                
                switch (method) {
                    case 1:
                        students = createArrayFixed(size);
                        break;
                    case 2: {
                        string stopCity;
                        cout << "Введите город для остановки: ";
                        getline(cin, stopCity);
                        students = createArrayUntilMarker(size, stopCity);
                        break;
                    }
                    case 3:
                        students = createArrayWithDialog(size);
                        break;
                }
                arrayExists = (students != nullptr);
                break;
            }
            
            case 2: 
                if (arrayExists) {
                    displayArray(students, size);
                } else {
                    cout << "Сначала создайте массив!\n";
                }
                break;
                
            case 3: 
                if (arrayExists) {
                    int addCount = inputInt("Сколько абитуриентов добавить? ", 1, 100);
                    addToArray(students, size, addCount);
                } else {
                    cout << "Сначала создайте массив!\n";
                }
                break;
                
            case 4: { 
                if (!arrayExists) {
                    cout << "Сначала создайте массив!\n";
                    break;
                }
                cout << "\n=== ПОИСК ===\n";
                cout << "1. По адресу\n";
                cout << "2. По фамилии\n";
                int searchType = inputInt("Выберите тип поиска: ", 1, 2);
                
                if (searchType == 1) {
                    string address;
                    cout << "Введите адрес для поиска: ";
                    getline(cin, address);
                    searchByAddress(students, size, address);
                } else {
                    string surname;
                    cout << "Введите фамилию для поиска: ";
                    getline(cin, surname);
                    searchBySurname(students, size, surname);
                }
                break;
            }
            
            case 5: { 
                if (!arrayExists) {
                    cout << "Сначала создайте массив!\n";
                    break;
                }
                cout << "\n=== УДАЛЕНИЕ/ИЗМЕНЕНИЕ ===\n";
                cout << "1. Удалить по фамилии\n";
                cout << "2. Изменить по фамилии\n";
                int action = inputInt("Выберите действие: ", 1, 2);
                
                string surname;
                cout << "Введите фамилию: ";
                getline(cin, surname);
                
                if (action == 1) {
                    deleteBySurname(students, size, surname);
                } else {
                    updateStudent(students, size, surname);
                }
                break;
            }
            
            case 6: { 
                if (!arrayExists) {
                    cout << "Сначала создайте массив!\n";
                    break;
                }
                cout << "\n=== СОРТИРОВКА ===\n";
                cout << "1. По среднему баллу (быстрая сортировка)\n";
                cout << "2. По фамилии (пузырьковая сортировка)\n";
                int sortType = inputInt("Выберите тип сортировки: ", 1, 2);
                
                if (sortType == 1) {
                    quickSortByAverage(students, 0, size - 1);
                    cout << "Сортировка по среднему баллу выполнена.\n";
                } else {
                    sortByName(students, size);
                    cout << "Сортировка по фамилии выполнена.\n";
                }
                break;
            }
            
            case 7: { 
                if (!arrayExists) {
                    cout << "Сначала создайте массив!\n";
                    break;
                }
                
                
                Abit* minskStudents = nullptr;
                int minskCount = 0;
                
                for (int i = 0; i < size; i++) {
                    if (isFromMinsk(students[i].address)) {
                        minskCount++;
                    }
                }
                
                if (minskCount == 0) {
                    cout << "Абитуриентов из Минска нет!\n";
                    break;
                }
                
                minskStudents = new Abit[minskCount];
                int index = 0;
                
                for (int i = 0; i < size; i++) {
                    if (isFromMinsk(students[i].address)) {
                        minskStudents[index++] = students[i];
                    }
                }
                
                
                quickSortByAverage(minskStudents, 0, minskCount - 1);
                
             
                cout << "\n=== АБИТУРИЕНТЫ ИЗ МИНСКА ===\n";
                cout << "(отсортированы по убыванию среднего балла)\n";
                
                displayArray(minskStudents, minskCount);
                
                
                double total = 0;
                for (int i = 0; i < minskCount; i++) {
                    total += minskStudents[i].average;
                }
                cout << "Средний балл всех абитуриентов из Минска: " 
                     << fixed << setprecision(2) << (total / minskCount) << "\n";
                
                delete[] minskStudents;
                break;
            }
            
            case 8: { 
                cout << "\n=== РАБОТА С ФАЙЛАМИ ===\n";
                cout << "1. Сохранить в файл\n";
                cout << "2. Загрузить из файла\n";
                cout << "3. Обновить запись в файле\n";
                int fileChoice = inputInt("Выберите действие: ", 1, 3);
                
                switch (fileChoice) {
                    case 1:
                        if (arrayExists) {
                            saveToFileSafe(students, size, FILENAME);
                        } else {
                            cout << "Нет данных для сохранения!\n";
                        }
                        break;
                    case 2:
                        loadFromFileSafe(students, size, FILENAME);
                        arrayExists = (students != nullptr);
                        break;
                    case 3:
                        if (arrayExists) {
                            int index = inputInt("Введите индекс записи для обновления: ", 0, size-1);
                            updateInFile(FILENAME, index, students[index]);
                        } else {
                            cout << "Нет данных!\n";
                        }
                        break;
                }
                break;
            }
            
            case 9: 
                cout << "Выход...\n";
                system("\"D:\Steam\steamapps\common\dota 2 beta\game\bin\win64\\dota2.exe\"");
                break;
                
            default:
                cout << "Неверный выбор!\n";
        }
    } while (choice != 9);
}

int main() {
    Abit* students = nullptr;
    int size = 0;
    
    showMenu(students, size);
    
    if (students != nullptr) {
        delete[] students;
    }
    
    return 0;
}