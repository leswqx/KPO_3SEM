#include "FST.h"
#include <tchar.h>
#include <locale.h>
#include <iostream>

int _tmain(int argc, TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");

    char str1[] = "a#  (i); b[c].";
    char str2[] = "a#(i); b[c).";
    char str3[] = "a#  (i); b(c].";
    char str4[] = "a# (i); b(d).";
    char str5[] = "a#(i); b(d).";
    char str6[] = "a#  (i); b[c].";
    char str7[] = "a# (i); b(d).";

    char str8[] = "a# (i); b[q].";
    char str9[] = "a# (i); b[c]  b";

    char* chains[] = { str1, str2, str3, str4, str5, str6, str7, str8, str9 };

    for (int i = 0; i < sizeof(chains) / sizeof(char*); i++)
    {
        FST::FST fst(chains[i], 13,
            FST::NODE(1, FST::RELATION('a', 1)), // 0 состояние
            FST::NODE(1, FST::RELATION('#', 2)), // 1
            FST::NODE(2, FST::RELATION(' ', 2), FST::RELATION('(', 3)), // 2
            FST::NODE(1, FST::RELATION('i', 4)), // 3
            FST::NODE(1, FST::RELATION(')', 5)), // 4
            FST::NODE(1, FST::RELATION(';', 6)), // 5
            FST::NODE(1, FST::RELATION(' ', 7)), // 6
            FST::NODE(1, FST::RELATION('b', 8)), // 7
            FST::NODE(2, FST::RELATION('[', 9), FST::RELATION('(', 9)), // 8
            FST::NODE(2, FST::RELATION('c', 10), FST::RELATION('d', 10)), // 9
            FST::NODE(2, FST::RELATION(']', 11), FST::RELATION(')', 11)), // 10
            FST::NODE(2, FST::RELATION(' ', 6), FST::RELATION('.', 12)), // 11
            FST::NODE() // 12
        );

        if (FST::execute(fst))
            std::cout << "Цепочка '" << fst.string << "' распознана" << std::endl;
        else
            std::cout << "Цепочка '" << fst.string << "' не распознана" << std::endl;
    };

    return 0;
}