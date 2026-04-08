#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>

using namespace std;

// Структура елемента однонаправленого списку
struct PatientNode {
    string surname;
    string diagnosis;
    int arrivalTime; // Час приходу (в хвилинах від початку робочого дня)
    int waitTime;    // Час перебування у черзі
    PatientNode* next;
};

// Функція, яка створює та повертає новий вузол
PatientNode* createNode(string surname, string diagnosis, int arrivalTime) {
    PatientNode* newNode = new PatientNode;
    newNode->surname = surname;
    newNode->diagnosis = diagnosis;
    newNode->arrivalTime = arrivalTime;
    newNode->waitTime = 0; // За замовчуванням час очікування 0
    newNode->next = nullptr;
    return newNode;
}

// Функція, яка додає елемент в кінець списку
void addPatientToEnd(PatientNode*& head, PatientNode*& tail, string surname, string diagnosis, int arrivalTime) {
    PatientNode* newNode = createNode(surname, diagnosis, arrivalTime);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }
}

// Функція, яка обчислює час очікування в черзі для кожного пацієнта
void calculateWaitTimes(PatientNode* head, int serviceTime) {
    int currentTime = 0; // Поточний час лікаря
    PatientNode* current = head;

    while (current != nullptr) {
        // Якщо лікар звільнився раніше, ніж прийшов пацієнт, зміщуємо час
        if (currentTime < current->arrivalTime) {
            currentTime = current->arrivalTime;
        }

        // Час очікування = час початку прийому - час приходу
        current->waitTime = currentTime - current->arrivalTime;

        // Час після завершення прийому цього пацієнта
        currentTime += serviceTime;

        current = current->next;
    }
}

// Функція, яка шукає і повертає максимальний час перебування у черзі
int findMaxWaitTime(PatientNode* head) {
    int maxWait = 0;
    PatientNode* current = head;
    while (current != nullptr) {
        if (current->waitTime > maxWait) {
            maxWait = current->waitTime;
        }
        current = current->next;
    }
    return maxWait;
}

// Функція, яка обчислює і повертає максимальну кількість людей у черзі
int findMaxQueueSize(PatientNode* head, int serviceTime) {
    int maxQueueSize = 0;
    PatientNode* current = head;

    // Перевіряємо стан черги на момент приходу кожного нового пацієнта
    while (current != nullptr) {
        int waitingCount = 0;
        PatientNode* temp = head;
        bool doctorBusy = false;

        // Проходимо по всіх, хто прийшов раніше за поточного
        while (temp != current) {
            int startServiceTime = temp->arrivalTime + temp->waitTime;
            int finishTime = startServiceTime + serviceTime;

            if (finishTime > current->arrivalTime) {
                doctorBusy = true; // Лікар зайнятий, бо хтось ще на прийомі
                // Якщо прийом цього попереднього пацієнта ще не почався, він у черзі
                if (startServiceTime > current->arrivalTime) {
                    waitingCount++;
                }
            }
            temp = temp->next;
        }

        // Якщо лікар зайнятий, то поточний пацієнт (current) теж сідає в чергу
        if (doctorBusy) {
            waitingCount++;
        }

        if (waitingCount > maxQueueSize) {
            maxQueueSize = waitingCount;
        }

        current = current->next;
    }
    return maxQueueSize;
}

// Функція, яка роздруковує список пацієнтів
void printPatients(PatientNode* head) {
    cout << "------------------------------------------------------------------\n";
    cout << left << setw(15) << "Прізвище"
        << setw(20) << "Діагноз"
        << setw(15) << "Прихід (хв)"
        << "Час у черзі (хв)\n";
    cout << "------------------------------------------------------------------\n";
    PatientNode* current = head;
    while (current != nullptr) {
        cout << left << setw(15) << current->surname
            << setw(20) << current->diagnosis
            << setw(15) << current->arrivalTime
            << current->waitTime << "\n";
        current = current->next;
    }
    cout << "------------------------------------------------------------------\n";
}

// Функція для звільнення пам'яті (очищення списку)
void freeList(PatientNode*& head) {
    PatientNode* current = head;
    while (current != nullptr) {
        PatientNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    PatientNode* head = nullptr;
    PatientNode* tail = nullptr;

    // 1. Формування заданого списку (4 пацієнти з інтервалом 5 хв)
    addPatientToEnd(head, tail, "Іваненко", "Грип", 0);
    addPatientToEnd(head, tail, "Петренко", "Бронхіт", 5);
    addPatientToEnd(head, tail, "Сидоренко", "Ангіна", 10);
    addPatientToEnd(head, tail, "Коваленко", "Мігрень", 15);

    // 2. Виведення початкового списку (до розрахунків)
    cout << "Список пацієнтів ДО початку моделювання (черга ще не сформована):\n";
    printPatients(head);

    // 3. Завдання
    int serviceTime = 15; // Час прийому одного пацієнта

    //  обчислюємо час очікування
    calculateWaitTimes(head, serviceTime);

    // Шукаємо результати
    int maxWaitTime = findMaxWaitTime(head);
    int maxQueueSize = findMaxQueueSize(head, serviceTime);

    // 4. Вивести результат на екран
    cout << "\nПроцес моделювання (прийом пацієнтів по 15 хв)...\n";
    cout << "\nСписок пацієнтів ПІСЛЯ розрахунку часу у черзі:\n";
    printPatients(head);

    cout << "\n=== РЕЗУЛЬТАТИ ===\n";
    cout << "Максимальний час сидіння пацієнтів в черзі: " << maxWaitTime << " хвилин.\n";
    cout << "Максимальна кількість людей у черзі: " << maxQueueSize << " осіб.\n";

    // Очищення виділеної пам'яті
    freeList(head);

    return 0;
}