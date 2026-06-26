#include "stdafx.h"
#include <iostream>
#include "Error.h"		//обработка ошибок
#include "Parm.h"		//обработка параметров
#include "Log.h"		//работа с протоколом
#include "In.h"			//ввод исходного файла
#include "Out.h"
#include <cwchar>
#include <time.h>


using namespace std;


int _tmain(int argc, _TCHAR* argv[])
{
	setlocale(LC_ALL, "russian");

	cout << "---- тест getparm ----" << endl;
	try
	{
		Parm::PARM parm = Parm::getparm(argc, argv);
		wcout << "-in:" << parm.in << ", -out:" << parm.out << ", -log:" << parm.log << endl << endl;
	}
	catch (Error::ERROR e)
	{
		cout << "ID: " << e.id << " Сообщение: " << e.message << " Строка: " << e.inext.line << " Позиция:" << e.inext.col << endl;
	}


	cout << "---- тест getin----" << endl;
	try
	{
		Parm::PARM parm = Parm::getparm(argc, argv);
		In::IN in = In::getin(parm.in);
		cout << in.text << endl;
		cout << "Всего символов: " << in.size << endl;
		cout << "Всего строк: " << in.lines << endl;
		cout << "Пропущено: " << in.ignore << endl;
	}
	catch (Error::ERROR e)
	{
		cout << "ID: " << e.id << " Сообщение: " << e.message << " Строка: " << e.inext.line << " Позиция:" << e.inext.col << endl;
	}
	cout << "-------------------------------------------------------------------------" << endl;


	Log::LOG log = Log::INITLOG;
	Out::OUT out = Out::INITOUT;

	try
	{
		Parm::PARM parm = Parm::getparm(argc, argv);
		log = Log::getlog(parm.log);
		Log::WriteLine(log, (char*)"Тест", (char*)" без ошибок ", "");
		Log::WriteLine(log, (wchar_t*)L"Тест", (wchar_t*)L" без ошибок \n", L"");
		Log::WriteLog(log);
		Log::WriteParm(log, parm);
		In::IN in = In::getin(parm.in);
		Log::WriteIn(log, in);
		Log::Close(log);
		// создаём .out файл
		Out::OUT out = Out::getout(parm.out);

		if (in.size > 0) {
			Out::WriteIn(out, in);   // записываем результат
		}
		Out::Close(out);
	}

	catch (Error::ERROR e)
	{
		Log::WriteError(log, e);
		// если out не был создан — создаём fallback-файл
		if (out.stream == NULL) {
			out = Out::getout((wchar_t*)L"text.out");
		}
		Out::WriteError(out, e);
	};
	system("pause");

	return 0;
}
