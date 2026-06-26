#include "stdafx.h"
#include "Out.h"

using namespace std;

namespace Out
{
    OUT getout(wchar_t outfile[])
    {
        OUT out;
        out.stream = new std::ofstream;
        out.stream->open(outfile);
        if (!out.stream->is_open())
        {
            throw ERROR_THROW(113);   // код ошибки для файла .out
        }
        wcscpy_s(out.outfile, outfile);
        return out;
    }

    void WriteLine(OUT out, char* c, ...)
    {
        char** pc = &c;
        while (*pc != "")
        {
            *out.stream << *pc;
            pc++;
        }
        *out.stream << std::endl;
    }

    void WriteLine(OUT out, wchar_t* c, ...)
    {
        wchar_t** pc = &c;
        char buffer[1024] = "";
        char temp[1024] = "";
        while (*pc != L"")
        {
            wcstombs_s(0, buffer, *pc, IN_MAX_LEN_TEXT);
            strcat_s(temp, buffer);
            pc++;
        }
        *out.stream << temp << std::endl;
    }

    void WriteIn(OUT out, In::IN in)
    {
        *out.stream << "=== Результат преобразования входных данных ===" << endl;
        *out.stream << in.text << endl;   // предполагается, что в IN::IN хранится преобразованный текст
    }

    void WriteError(OUT out, Error::ERROR error)
    {

        if (error.inext.line != -1)
        {
            *out.stream << "Строка: " << error.inext.line
                << " Позиция: " << error.inext.col
                << endl;
        }
    }

    void Close(OUT out)
    {
        out.stream->close();
        delete out.stream;
    }
}
