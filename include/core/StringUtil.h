#pragma once

// Custom string utility functions to replace cstring and string libraries
// Declarations only to avoid redefinition errors (implementation in .cpp)

bool my_strcmp(const char* s1, const char* s2);
void my_itoa(int value, char* buffer);
void my_strcat(char* dest, const char* src);
void my_strcpy(char* dest, const char* src);
