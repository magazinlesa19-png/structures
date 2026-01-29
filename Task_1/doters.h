#ifndef ABITURIENT_H
#define ABITURIENT_H

#include <string>
#include <fstream>
using namespace std;

union MarksUnion {
    int marks_array[3];
    struct {
        int math;
        int physics;
        int language;
    } subjects;
    struct {
        int first;
        int second;
        int third;
    } order;
};

struct Abiturient {
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string address;
    MarksUnion marks;
    char marks_type;
    double average;
};

typedef Abiturient Abit;

Abit* createArrayFixed(int& size);
Abit* createArrayUntilMarker(int& size, const std::string& stopCity);
Abit* createArrayWithDialog(int& size);

void displayArray(const Abit* arr, int size);

void addToArray(Abit*& arr, int& size, int addCount);

void searchByAddress(const Abit* arr, int size, const std::string& address);
void searchBySurname(const Abit* arr, int size, const std::string& surname);

void deleteBySurname(Abit*& arr, int& size, const std::string& surname);
void updateStudent(Abit* arr, int size, const std::string& surname);

void quickSortByAverage(Abit* arr, int left, int right);
void sortByName(Abit* arr, int size);

void showMenu(Abit*& students, int& size);

int getMark(const Abit& student, int index);
double calculateAverage(Abit& student);
bool isFromMinsk(const std::string& address);
void inputStudent(Abit& student);
void inputMarks(Abit& student);
int inputInt(const std::string& prompt, int minVal, int maxVal);

void saveToFileSafe(const Abit* arr, int size, const std::string& filename);
void loadFromFileSafe(Abit*& arr, int& size, const std::string& filename);
void updateInFile(const std::string& filename, int index, const Abit& student);

#endif