#include <iostream>
#include <unistd.h>

int main() {
    int target_value = 0;
    
    std::cout << "PID процесу: " << getpid() << "\n";
    std::cout << "Адреса змінної: " << &target_value << "\n\n";

    while (true) {
        std::cout << "Введіть нове число: ";
        std::cin >> target_value;
        std::cout << "[Ціль] Значення оновлено на: " << target_value << "\n\n";
    }

    return 0;
}
