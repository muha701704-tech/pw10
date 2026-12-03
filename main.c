#include <stdio.h>
#include "stringfunc.h"

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: ./main route\n");
        return 2;
    }

    if (compare(argv[1], "1") == 0)
    {
        return task1();
    }
    else if (compare(argv[1], "2/7") == 0)
    {
        return task2();
    }
    else if (compare(argv[1], "3/3") == 0)
    {
        return task3();
    }
    else if (compare(argv[1], "4/5") == 0)
    {
        return task4();
    }
    else
    {
        fprintf(stderr, "Unknown route\n");
        return 4;
    }
    return 0;
}


