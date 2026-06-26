#include <iostream>
#include <fstream>

int main() {
    setlocale(LC_ALL, "rus");

    int number = 12;
    std::string text = "Hellow ASM";

    if (text.length() > 127) {
        std::cerr << "Ошибка: строка слишком длинная! Максимум 127 символов." << std::endl;
        return 1;
    }

    std::ofstream file("data.bin", std::ios::binary);

    uint8_t type_int = 0x01;
    file.write((char*)&type_int, sizeof(type_int));
    file.write((char*)&number, sizeof(number));

    uint8_t type_str = 0x02;
    uint8_t length = text.length();
    file.write((char*)&type_str, sizeof(type_str));
    file.write((char*)&length, sizeof(length));
    file.write(text.c_str(), length);

    file.close();

    std::cout << "Данные сериализованы в data.bin\n";
    std::cout << "Число: " << number << std::endl;
    std::cout << "Строка: " << text << " (длина: " << (int)length << ")" << std::endl;

    return 0;
}