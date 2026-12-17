#include <iostream>
#include <string>
#include "Inventory.h"
#include "SearchModule.h"
#include "AuditModule.h"
#include "FileModule.h"

void printDevices(const std::vector<Device>& list) {
    if (list.empty()) {
        std::cout << "Список пуст.\n";
        return;
    }
    for (const auto& d : list) {
        std::cout << "[" << d.id << "] " << d.name << " | " << d.department
                  << " | Лет: " << d.yearsInUse << " | Исправен: " << (d.isWorking ? "Да" : "Нет")
                  << "\n";
    }
}

int main() {
    Inventory inv;
    inv.addDevice("Ноутбук Lenovo", "Бухгалтерия", 4, true);
    inv.addDevice("Принтер HP", "Отдел кадров", 7, false);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== InventoCPP ===\n"
                  << "1. Показать все | 2. Поиск | 3. Аудит износа | 4. Сохранить в файл | 0. Выход\n"
                  << "Выбор: ";
        std::cin >> choice;

        if (choice == 1) {
            printDevices(inv.getAll());
        } 
        else if (choice == 2) {
            std::cout << "1. По отделу | 2. Неисправные: ";
            int subChoice;
            std::cin >> subChoice;
            if (subChoice == 1) {
                std::cout << "Введите отдел: ";
                std::cin.ignore();
                std::string dept;
                std::getline(std::cin, dept);
                printDevices(SearchModule::findByDepartment(inv.getAll(), dept));
            } else if (subChoice == 2) {
                printDevices(SearchModule::getBrokenDevices(inv.getAll()));
            }
        } 
        else if (choice == 3) {
            int toWriteOff = AuditModule::countForWriteOff(inv.getAll());
            std::cout << "Устройств, подлежащих списанию: " << toWriteOff << "\n";
        } 
        else if (choice == 4) {
            if (FileModule::saveToFile(inv.getAll(), "inventory.txt")) {
                std::cout << "Реестр сохранён в inventory.txt\n";
                auto loaded = FileModule::loadFromFile("inventory.txt");
                std::cout << "Проверка чтения (загружено записей: " << loaded.size() << "):\n";
                printDevices(loaded);
            } else {
                std::cout << "Ошибка открытия файла для записи.\n";
            }
        }
    }
    return 0;
}
