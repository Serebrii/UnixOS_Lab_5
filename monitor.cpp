#include <iostream>
#include <string>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Використання: " << argv[0] << " <PID> <Адреса_в_Hex>\n";
        return 1;
    }

    pid_t pid = std::stoi(argv[1]);
    long long addr = std::stoull(argv[2], nullptr, 16);

    std::string mem_path = "/proc/" + std::to_string(pid) + "/mem";

    int fd = open(mem_path.c_str(), O_RDONLY);
    if (fd == -1) {
        std::cerr << "Помилка доступу до " << mem_path << ". Запустіть через sudo.\n";
        return 1;
    }

    int current_value = 0;
    int last_value = -1;

    std::cout << "Моніторинг PID " << pid << " за адресою " << std::hex << addr << std::dec << "...\n";

    while (true) {
        if (pread(fd, &current_value, sizeof(current_value), addr) == -1) {
            std::cerr << "Помилка читання пам'яті.\n";
            break;
        }

        if (current_value != last_value) {
            std::cout << "[Монітор] Виявлено зміну! Нове значення: " << current_value << "\n";
            last_value = current_value;
        }
        
        usleep(500000);
    }

    close(fd);
    return 0;
}
