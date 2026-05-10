#include "Utils.h"

int my_strlen(const char* str) {
    if (!str) return 0;
    int len = 0;
    while (*(str + len) != '\0') {
        len++;
    }
    return len;
}

void my_strcpy(char* dest, const char* src) {
    if (!dest || !src) return;
    int i = 0;
    while (*(src + i) != '\0') {
        *(dest + i) = *(src + i);
        i++;
    }
    *(dest + i) = '\0';
}

int my_strcmp(const char* str1, const char* str2) {
    if (!str1 || !str2) return 0;
    int i = 0;
    while (*(str1 + i) != '\0' && *(str2 + i) != '\0') {
        if (*(str1 + i) != *(str2 + i)) {
            return *(str1 + i) - *(str2 + i);
        }
        i++;
    }
    return *(str1 + i) - *(str2 + i);
}

void my_strconcat(char* dest, const char* src) {
    if (!dest || !src) return;
    int destLen = my_strlen(dest);
    int i = 0;
    while (*(src + i) != '\0') {
        *(dest + destLen + i) = *(src + i);
        i++;
    }
    *(dest + destLen + i) = '\0';
}

char my_tolower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

bool my_streq_nocase(const char* str1, const char* str2) {
    if (!str1 || !str2) return false;
    int i = 0;
    while (*(str1 + i) != '\0' && *(str2 + i) != '\0') {
        if (my_tolower(*(str1 + i)) != my_tolower(*(str2 + i))) {
            return false;
        }
        i++;
    }
    return *(str1 + i) == *(str2 + i);
}

int my_atoi(const char* str) {
    if (!str) return 0;
    int res = 0;
    int sign = 1;
    int i = 0;
    if (*(str + i) == '-') {
        sign = -1;
        i++;
    }
    while (*(str + i) >= '0' && *(str + i) <= '9') {
        res = res * 10 + (*(str + i) - '0');
        i++;
    }
    return res * sign;
}

double my_atof(const char* str) {
    if (!str) return 0.0;
    double res = 0.0;
    int sign = 1;
    int i = 0;
    if (*(str + i) == '-') {
        sign = -1;
        i++;
    }
    while (*(str + i) >= '0' && *(str + i) <= '9') {
        res = res * 10.0 + (*(str + i) - '0');
        i++;
    }
    if (*(str + i) == '.') {
        i++;
        double fraction = 1.0;
        while (*(str + i) >= '0' && *(str + i) <= '9') {
            fraction *= 0.1;
            res += (*(str + i) - '0') * fraction;
            i++;
        }
    }
    return res * sign;
}

void my_itoa(int value, char* str) {
    if (!str) return;
    int i = 0;
    bool isNegative = false;
    if (value == 0) {
        *(str + i++) = '0';
        *(str + i) = '\0';
        return;
    }
    if (value < 0) {
        isNegative = true;
        value = -value;
    }
    while (value != 0) {
        int rem = value % 10;
        *(str + i++) = (rem > 9) ? (rem - 10) + 'a' : rem + '0';
        value = value / 10;
    }
    if (isNegative) {
        *(str + i++) = '-';
    }
    *(str + i) = '\0';
    
    // Reverse
    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = *(str + start);
        *(str + start) = *(str + end);
        *(str + end) = temp;
        start++;
        end--;
    }
}

void my_ftoa(double value, char* str) {
    if (!str) return;
    int intPart = (int)value;
    double floatPart = value - (double)intPart;
    if (floatPart < 0) floatPart = -floatPart;
    
    my_itoa(intPart, str);
    int len = my_strlen(str);
    *(str + len++) = '.';
    
    // 2 decimal places
    floatPart *= 100;
    int frac = (int)floatPart;
    if (frac < 10) {
        *(str + len++) = '0';
    }
    my_itoa(frac, str + len);
}

char* my_strdup(const char* str) {
    if (!str) return nullptr;
    int len = my_strlen(str);
    char* dup = new char[len + 1];
    my_strcpy(dup, str);
    return dup;
}
