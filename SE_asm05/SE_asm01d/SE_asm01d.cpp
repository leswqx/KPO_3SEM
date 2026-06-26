#include <iostream>
#include "pch.h"
#include <cstdlib>

extern "C"
{
    int getmax(int* arr, int size)
    {
        if (arr == nullptr || size <= 0) return 0;

        int max = arr[0];
        for (int i = 1; i < size; i++)
        {
            if (max < arr[i])
                max = arr[i];
        }
        return max;
    }

    int getmin(int* arr, int size)
    {
        if (arr == nullptr || size <= 0) return 0;

        int min = arr[0];
        for (int i = 1; i < size; i++)
        {
            if (min > arr[i])
                min = arr[i];
        }
        return min;
    }

    void get_pause()
    {
        system("pause");
    }
}