#include "../../include/core/StringUtil.h"

bool my_strcmp(const char* s1, const char* s2)
{
    if (!s1 || !s2) return false;
    while (*s1 && *s2)
    {
        if (*s1 != *s2) return false;
        s1++;
        s2++;
    }
    return *s1 == *s2;
}

void my_itoa(int value, char* buffer)
{
    if (value == 0)
    {
        buffer[0] = '0';
        buffer[1] = '\0';
        return;
    }

    int i = 0;
    bool negative = false;
    if (value < 0)
    {
        negative = true;
        value = -value;
    }

    while (value > 0)
    {
        buffer[i++] = (value % 10) + '0';
        value /= 10;
    }

    if (negative) buffer[i++] = '-';
    buffer[i] = '\0';

    // Reverse the buffer
    for (int j = 0; j < i / 2; j++)
    {
        char temp = buffer[j];
        buffer[j] = buffer[i - j - 1];
        buffer[i - j - 1] = temp;
    }
}

void my_strcat(char* dest, const char* src)
{
    while (*dest) dest++;
    while (*src) *dest++ = *src++;
    *dest = '\0';
}

void my_strcpy(char* dest, const char* src)
{
    while (*src) *dest++ = *src++;
    *dest = '\0';
}
