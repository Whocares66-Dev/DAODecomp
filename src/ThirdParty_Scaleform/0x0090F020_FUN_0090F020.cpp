#include <string.h>
#include <ctype.h>
// Compares up to a specified number of characters without case, then compares lengths.
// FUNCTION: 0x0090F020
int __stdcall FUN_0090F020(const char* a, const char* b, int n)
{
    if (n) {
        const char* first = a;
        int originalN = n;
        const char* originalB = b;
        int x, y;
        do {
            x = tolower(*first++);
            y = tolower(*b++);
            --n;
            if (!n || !x) break;
            if (x != y) return x-y;
        } while (*b);
        if (x == y && (n || *b)) return originalN - (int)strlen(originalB);
        return x-y;
    }
    return -(int)strlen(b);
}

