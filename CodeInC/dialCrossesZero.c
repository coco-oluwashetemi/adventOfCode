/*
 *
 * This is a dial that moves from 0 - 99
 * depending on the input it gets it can either move forward or backwards
 * This code counts how many times the dial crosses zero depending on the input
 *
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    FILE *mainFile = fopen("dial.txt", "r");
    char values[5000][7];
    char valuesNot1[5000][6];
    int digits[5000];
    int count = 0;
    int dial = 50;
    int zeroCounter = 0;
    if (!mainFile)
    {
        printf("file could not be opened");
    }

    while (fgets(values[count], 7, mainFile))
    {
        strncpy(valuesNot1[count], values[count] + 1, 5);
        digits[count] = atoi(valuesNot1[count]);

        if (values[count][0] == 'R')
        {
            if (dial == 0 && digits[count] >= 100)
            {
                dial = dial + digits[count];
                while (dial >= 100)
                {
                    dial -= 100;
                    zeroCounter++;
                }
            }
            else if (dial == 0 && digits[count] < 100)
            {
                dial = dial + digits[count];
            }
            else
            {
                dial = dial + digits[count];
                while (dial >= 100)
                {
                    dial -= 100;
                    zeroCounter++;
                }
            }
        }
        else if (values[count][0] == 'L')
        {
            dial += 1000;
            dial = dial - digits[count];
            while (dial <= 0)
            {
                dial += 100;
                zeroCounter++;
            }
            if (dial % 100 == 0)
            {
                dial = 0;
            }
            else
            {
                dial = dial % 100;
            }
        }

        printf("\nCurrent dial position: %d\n", dial);
        printf("Current zero crossings: %d\n", zeroCounter);

        count++;
    }
    fclose(mainFile);
    printf("The dial crossed zero %d times\n", zeroCounter);

    return 0;
}