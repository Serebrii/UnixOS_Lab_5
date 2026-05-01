#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Використання: " << argv[0] << " /dev/input/eventX\n";
        return 1;
    }

    const char* dev_path = argv[1];
    
    int fd = open(dev_path, O_RDONLY);
    if (fd == -1) {
        std::cerr << "Помилка відкриття " << dev_path << ". Необхідні права root (sudo).\n";
        return 1;
    }

    struct input_event ev;
    std::cout << "Прослуховування пристрою " << dev_path << "...\n";
    std::cout << "Натискайте клавіші у будь-якому вікні.\n";

    while (true) {
        ssize_t bytes = read(fd, &ev, sizeof(ev));
        
        if (bytes == (ssize_t)sizeof(ev)) {
            if (ev.type == EV_KEY && ev.value == 1) {
                std::cout << "[Hook] Натиснуто клавішу з кодом: " << ev.code << "\n";
            }
        }
    }

    close(fd);
    return 0;
}
