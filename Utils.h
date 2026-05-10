#ifndef UTILS_H
#define UTILS_H

int my_strlen(const char* str);
void my_strcpy(char* dest, const char* src);
int my_strcmp(const char* str1, const char* str2);
void my_strconcat(char* dest, const char* src);
char my_tolower(char c);
bool my_streq_nocase(const char* str1, const char* str2);
int my_atoi(const char* str);
double my_atof(const char* str);
void my_itoa(int value, char* str);
void my_ftoa(double value, char* str);
char* my_strdup(const char* str);

#endif
