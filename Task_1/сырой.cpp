#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <utility>
#include <iomanip>
#include <sstream>
using namespace std;

const string city = "Minsk";
const string city2 = "Минск";

struct roshpit {
    string name;
    string surname;
    string otchestvo;
    string town;
    int mark_1;
    int mark_2;
    int mark_3;
    double average;
};

bool ifFromMinsk(const roshpit& student){
    return (student.town == city) || (student.town == city2);
}

bool cmpByAverage(const roshpit& a, const roshpit& b) {
    return a.average > b.average;  
}

bool cmpByName(const roshpit& a, const roshpit& b) {
    return a.name < b.name;
}

int main() {
    int sumdoters;
    cout << "Введите количество студентов: ";
    cin >> sumdoters;
    cin.ignore();
    vector <roshpit> a(sumdoters);
     cout << "\nВведите данные студентов (в каждой строке через пробел):\n";
    cout << "Имя Фамилия Отчество Адрес Оценка1 Оценка2 Оценка3\n";
    cout << "Пример: Иван Петров Иванович Minsk 8 9 7\n\n";
    for (int i =0; i<sumdoters; i++){
              cout << "Студент #" << i + 1 << ": ";
        string line;
        getline(cin, line);
        stringstream ss(line);
        ss >> a[i].name >> a[i].surname >> a[i].otchestvo 
           >> a[i].town >> a[i].mark_1 >> a[i].mark_2 >> a[i].mark_3;
       a[i].average = (a[i].mark_1 + a[i].mark_2 + a[i].mark_3)/3;
    }
    vector<roshpit> minsk_students;
    for (const auto& student : a){
        if (ifFromMinsk(student)){
            minsk_students.push_back(student);
        }
        }
        if (minsk_students.empty()){
            cout << "\nСтудентов из Минска нет!";
            return 0;
    }

     sort(minsk_students.begin(), minsk_students.end(), cmpByAverage);
     const int w_name = 12;      
    const int w_surname = 12;
    const int w_otchestvo = 15;
    const int w_town = 10;
    const int w_mark = 6;
    const int w_avg = 10; 
    int total_width = w_name + w_surname + w_otchestvo + w_town + 
                      w_mark*3 + w_avg + 6;
 cout << "\n" << string(90, '=') << "\n";
    cout << "СТУДЕНТЫ ИЗ МИНСКА (отсортированы по среднему баллу)\n";
    cout << string(90, '=') << "\n\n";
    

    cout << left 
         << setw(w_name) << "Имя"
         << " "
         << setw(w_surname) << "Фамилия"
         << " " << " " << " " << " " << " " << " " 
         << setw(w_otchestvo) << "Отчество"
         << " "
         << " "
         << " " << " " << " " << " " << " " << " " << " "  << " " << " " 
         << setw(w_town) << "Город"
         << " " << " " << " " << " " << " " << " "  << " "  << " "  << " " << " " << " " 
         << right
         << setw(w_mark) << "Оц.1"
         << " " << " " << " " 
         << setw(w_mark) << "Оц.2"
         << " " << " " << " " 
         << setw(w_mark) << "Оц.3"
         << " " << " " << " "  
         << setw(w_avg) << "Средний"
         << " "
         << left << "\n";
    
    cout << string(total_width, '-') << "\n";
    
    for (const auto& student : minsk_students) {
        cout << left 
             << setw(w_name) << student.name
             << " "
             << setw(w_surname) << student.surname
             << " "
             << setw(w_otchestvo) << student.otchestvo
             << " "
             << setw(w_town) << student.town
             << " "
             << right
             << " "
             << setw(w_mark) << student.mark_1
             << " "
             << setw(w_mark) << student.mark_2
             << " "
             << setw(w_mark) << student.mark_3
             << " "
             << setw(w_avg) << fixed << setprecision(2) << student.average
             << left << "\n";
    }

    cout << string(total_width, '-') << "\n";
    cout << "Всего студентов из Минска: " << minsk_students.size() << "\n";
    return 0;
}