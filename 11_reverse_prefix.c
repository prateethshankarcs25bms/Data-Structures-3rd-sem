#include <string.h>

char* reversePrefix(char* word, char ch)
{
    char *end = strchr(word, ch);
    if (end == NULL)
        return word;

    for (char *start = word; start < end; start++, end--) {
        char t = *start;
        *start = *end;
        *end = t;
    }
    return word;
}
