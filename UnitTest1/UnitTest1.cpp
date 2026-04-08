#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include "../lab3.7/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    TEST_CLASS(PatientQueueTests)
    {
    public:

        // Тест 1: Перевірка правильного додавання елемента у список
        TEST_METHOD(TestAddPatientAndCreateNode)
        {
            PatientNode* head = nullptr;
            PatientNode* tail = nullptr;

            addPatientToEnd(head, tail, "Іваненко", "ГРВІ", 5);

            Assert::IsNotNull(head);
            Assert::IsTrue(head->surname == "Іваненко");
            Assert::AreEqual(5, head->arrivalTime);
            Assert::AreEqual(0, head->waitTime); 

            freeList(head);
        }

        // Тест 2: Перевірка логіки розрахунку часу очікування та максимального часу
        TEST_METHOD(TestWaitTimesCalculations)
        {
            PatientNode* head = nullptr;
            PatientNode* tail = nullptr;

            // Формуємо список як в умові (інтервал 5 хв)
            addPatientToEnd(head, tail, "P1", "D1", 0);
            addPatientToEnd(head, tail, "P2", "D2", 5);
            addPatientToEnd(head, tail, "P3", "D3", 10);
            addPatientToEnd(head, tail, "P4", "D4", 15);

            int serviceTime = 15;
            calculateWaitTimes(head, serviceTime);

            // Перевіряємо час у черзі для кожного:
            PatientNode* current = head;
            Assert::AreEqual(0, current->waitTime);  // 1-й зайшов одразу

            current = current->next;
            Assert::AreEqual(10, current->waitTime); // 2-й чекав (15 - 5 = 10)

            current = current->next;
            Assert::AreEqual(20, current->waitTime); // 3-й чекав (30 - 10 = 20)

            current = current->next;
            Assert::AreEqual(30, current->waitTime); // 4-й чекав (45 - 15 = 30)

            // Перевіряємо пошук максимуму
            int maxWait = findMaxWaitTime(head);
            Assert::AreEqual(30, maxWait);

            freeList(head);
        }

        // Тест 3: Перевірка логіки обчислення максимальної кількості людей у черзі
        TEST_METHOD(TestMaxQueueSizeLogic)
        {
            PatientNode* head = nullptr;
            PatientNode* tail = nullptr;

            // Ситуація з умови
            addPatientToEnd(head, tail, "P1", "D1", 0);
            addPatientToEnd(head, tail, "P2", "D2", 5);
            addPatientToEnd(head, tail, "P3", "D3", 10);
            addPatientToEnd(head, tail, "P4", "D4", 15);

            calculateWaitTimes(head, 15);

            int maxQueue = findMaxQueueSize(head, 15);

            // За логікою (інтервал 5, прийом 15) максимальна черга складає 2 особи
            Assert::AreEqual(2, maxQueue);

            freeList(head);
        }

        // Тест 4: Перевірка поведінки, коли лікар простоює
        TEST_METHOD(TestDoctorIdleTime)
        {
            PatientNode* head = nullptr;
            PatientNode* tail = nullptr;

            // Пацієнти приходять з великим інтервалом (черги немає бути взагалі)
            addPatientToEnd(head, tail, "P1", "D1", 0);
            addPatientToEnd(head, tail, "P2", "D2", 20); // Прийшов після завершення 1-го
            addPatientToEnd(head, tail, "P3", "D3", 40); // Прийшов після завершення 2-го

            calculateWaitTimes(head, 15);
            int maxWait = findMaxWaitTime(head);
            int maxQueue = findMaxQueueSize(head, 15);

            Assert::AreEqual(0, maxWait);  // Ніхто не чекав
            Assert::AreEqual(0, maxQueue); // Черги не було

            freeList(head);
        }
    };
}