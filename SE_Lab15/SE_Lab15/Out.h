#pragma once
#include "In.h"
#include "Parm.h"
#include "Error.h"

namespace Out // Работа с выходным файлом
{
    struct OUT
    {
        wchar_t outfile[PARM_MAX_SIZE];  // имя выходного файла
        std::ofstream* stream;           // выходной поток
    };

    static const OUT INITOUT{ L"", NULL };
    OUT getout(wchar_t outfile[]);                    // создать выходной файл
    void WriteLine(OUT out, char* c, ...);            // записать строку (char)
    void WriteLine(OUT out, wchar_t* c, ...);         // записать строку (wchar_t)
    void WriteIn(OUT out, In::IN in);                 // вывести результат преобразования
    void WriteError(OUT out, Error::ERROR error);     // вывести ошибку (строка и позиция)
    void Close(OUT out);                              // закрыть поток
}
