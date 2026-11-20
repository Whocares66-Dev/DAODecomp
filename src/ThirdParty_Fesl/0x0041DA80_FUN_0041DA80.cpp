#include <stdio.h>
namespace Fesl {
class FeslDateTime {
public:
    int FUN_0041D590(char*, int*);
    int FUN_0041D9F0(int, int, int, int, int, int);
    int FUN_0041DA80(char*);
};
// Parses a date and applies its components after resolving the month.
// FUNCTION: 0x0041DA80
int FeslDateTime::FUN_0041DA80(char* text) {
    char month[4] = {0};
    int e = 0, d = 0, c = 0, b = 0, a = 0;
    month[0] = 0;
    sscanf(text, "%3s-%02d-%4d %02d:%02d:%02d", month, &e, &d, &c, &b, &a);
    int result = FUN_0041D590(month, (int*)&text);
    if (result == 0)
        result = FUN_0041D9F0((int)text, e, d, c, b, a);
    return result;
}
}



