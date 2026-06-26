#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ifstream file("../Serializer/data.bin", std::ios::binary);

    if (!file) {
        std::cerr << "Ошибка: не могу открыть data.bin\n";
        return 1;
    }

    std::ofstream asmFile("data.asm");

    asmFile << "; Сгенерировано автоматически\n";
    asmFile << ".data\n";

    while (file) {
        uint8_t type;
        if (!file.read((char*)&type, sizeof(type))) break;

        if (type == 0x01)
        {
            int value;
            file.read((char*)&value, 4);

            asmFile << "myNumber dd " << value << "  ; целое число\n";
            std::cout << "Прочитано число: " << value << std::endl;
        } else if (type == 0x02) {
            uint8_t length;
            file.read((char*)&length, sizeof(length));

            std::string text(length, ' ');

            file.read(&text[0], length);

            asmFile << "myString db ";
            for (size_t i = 0; i < length; i++)
            {
                asmFile << (int)(unsigned char)text[i];
                if (i < length - 1)
                {
                    asmFile << ", ";
                }
            }

            asmFile << ", 0  ; строка: \"" << text << "\"\n";
            asmFile << "strLength equ " << (int)length << "  ; длина строки\n";
            
            std::cout << "Прочитана строка: \"" << text << "\" (длина: " << (int)length << ")\n";
        }
    }

    file.close();
    asmFile.close();

    std::cout << "ASM файл сгенерирован: data.asm\n";
    return 0;
}