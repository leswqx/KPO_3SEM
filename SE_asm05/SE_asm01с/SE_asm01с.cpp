#include <iostream>
#include <Windows.h>
#pragma comment(lib, "..\\Debug\\SE_asm01a.lib")
using namespace std;

extern "C"
{
	int __stdcall getmin(int*, int);
	int __stdcall getmax(int*, int);
}

int main()
{
	int array[10] = { -5, 5, 23, -1, 25, 8, -4, 22, 9, 0 };

	int minValue = getmin(array, 10);
	int maxValue = getmax(array, 10);

	int sum = maxValue + minValue;

	cout << "getmax + getmin = " << sum << endl;

	return 0;
}