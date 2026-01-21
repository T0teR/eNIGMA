//#include "ConsoleUI.h"
//#include <iostream>
//
//
//int main() {
//
//
//    setlocale(LC_CTYPE, "rus");    
//
//    std::cout << "=== Enigma Cracker - Итоговая версия ===\n\n";
//    std::cout << "Для демонстрации работы:\n";
//    std::cout << "1. Выберите режим симулятора (пункт 1)\n";
//    std::cout << "2. Введите настройки: роторы 1 2 3, кольца A A A, позиции B E K\n";
//    std::cout << "3. Введите текст: HELLOCRIBTEST\n";
//    std::cout << "4. Получите шифротекст: RQVESZNWAENHP\n";
//    std::cout << "5. В режиме взлома (пункт 2) используйте этот шифротекст с crib CRIB\n";
//    std::cout << "6. Программа найдет правильный ключ за 1-2 секунды\n\n";
//
//    ConsoleUI ui;
//    ui.Run();
//
//    std::cout << "\nПрограмма завершена. До свидания!\n";
//    return 0;
//}




#include "ConsoleUI.h"
#include <iostream>
#include <cstdlib>

int main() {
    // Настройка локали для русского текста
    setlocale(LC_ALL, "Russian");

    std::cout << "=============================================\n";
    std::cout << "     Enigma M3 Simulator & Cracker\n";
    std::cout << "     Версия с графической визуализацией\n";
    std::cout << "     SFML 2.6.1 + Интерактивный ввод\n";
    std::cout << "=============================================\n\n";

    std::cout << "Функции программы:\n";
    std::cout << "1. Шифрование/дешифрование в консоли\n";
    std::cout << "2. Взлом шифротекста с использованием crib\n";
    std::cout << "3. Сравнение алгоритмов взлома\n";
    std::cout << "4. Автоматические тесты\n";
    std::cout << "5. ГРАФИЧЕСКАЯ ВИЗУАЛИЗАЦИЯ (SFML 2.6.1)\n";
    std::cout << "   - Красные линии plugboard\n";
    std::cout << "   - Интерактивный ввод в реальном времени\n";
    std::cout << "   - Анимация роторов и лампочек\n\n";

    // Создание и запуск интерфейса
    ConsoleUI ui;
    ui.Run();

    std::cout << "\nПрограмма завершена. До свидания!\n";
    return 0;
}