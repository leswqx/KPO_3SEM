#include "stdafx.h"
#include "In.h"
#include "Error.h"
namespace In
{
    IN getin(wchar_t infile[])
    {
        int lines = 0;
        int cols = 0;
        int ignors = 0;
        int iter = 0;
        char* str = new char[MAX_LEN_LINE];
        unsigned char* code = new unsigned char[IN_MAX_LEN_TEXT];
        IN in;
        in.size = 0;
        std::fstream file(infile, std::fstream::in);

        // если невозможно открыть файл
        if (!file.is_open())
        {
            throw ERROR_THROW(110);
        }

        while (!file.eof())
        {
            lines++;
            // считываем данные с файла
            file.getline(str, MAX_LEN_LINE);

            for (int i = 0; i < strlen(str); i++)
            {
                cols++;
                unsigned char current_char = (unsigned char)str[i];
                int char_code = int(current_char);

                // если ввели запрещенный символ
                if (in.code[char_code] == IN::F)
                {
                    throw ERROR_THROW_IN(111, lines, cols);
                }
                // если ввели символ, который пропускаем
                else if (in.code[char_code] == IN::I)
                {
                    ignors++;
                    dell_in(str, i);
                    i--; // уменьшаем индекс, так как удалили символ
                    cols--; // уменьшаем позицию в строке
                }
                else if (in.code[char_code] >= 0 && in.code[char_code] < 256)
                {
                    // Заменяем символ на значение из таблицы
                    str[i] = (char)in.code[char_code];
                }
                // Для IN::T оставляем символ как есть
            }

            // Добавляем вертикальную черту вместо перевода строки
            if (lines > 1) // Не добавляем для первой строки в начале
            {
                code[iter++] = '|';
                in.size++;
            }

            // Копируем обработанную строку в результирующий текст
            for (int i = 0; i < strlen(str); i++)
            {
                if (iter < IN_MAX_LEN_TEXT - 1)
                {
                    code[iter++] = (unsigned char)str[i];
                    in.size++;
                }
            }

            cols = 0;
        }

        code[iter] = '\0';
        in.ignore = ignors;
        in.lines = lines;
        in.text = code;
        file.close();
        delete[] str;
        return in;
    }

	void dell_in(char* str, int index)
	{
		for (int i = index; i < strlen(str); i++)
		{
			str[i] = str[i + 1];
		}
	}
}