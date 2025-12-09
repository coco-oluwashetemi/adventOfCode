/*
* This is a dial that rotates from 0 - 99 
* It counts how many times the dial lands on zero
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main()
{
    FILE *mainFile = fopen("dial.txt", "r");
    if (!mainFile)
    {
        printf("File not found");
    }

    char values[5000][7];
    char valuesOnlyDigits[5000][6];
    int count = 0;
    int passStart = 50;
    int digits[5000];
    int amountOfZeros = 0;
    while (fgets(values[count], 7, mainFile))
    {
        printf("%s", values[count]);
        count++;
    }

    if (fclose(mainFile) == 0)
    {
        printf("\n\nclosedSuccessfully");
    }

    for (int i = 0; i < count; i++)
    {
        strncpy(valuesOnlyDigits[i], values[i] + 1, 6);
        valuesOnlyDigits[i][6] = '\0';
        digits[i] = atoi(valuesOnlyDigits[i]);
    }

        for (int i = 0; i < count; i++)
        {
            if (values[i][0] == 'R')
            {

                passStart = passStart + digits[i];
                passStart = passStart % 100;
                if (passStart == 0)
                {
                    amountOfZeros++;
                }
            }
            else if (values[i][0] == 'L')
            {

                passStart = passStart - digits[i];
                passStart = passStart % 100;
                if (passStart == 0)
                {
                    amountOfZeros++;
                }
            }
        }

        printf("\n\n%d", amountOfZeros);


    return 0;
}