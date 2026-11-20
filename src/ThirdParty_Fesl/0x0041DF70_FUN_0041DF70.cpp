#include <time.h>
#include <stdio.h>
#include <string.h>
extern unsigned char DAT_00BF1DE8;
// Prints a message with a timestamp at the beginning of a line.
// FUNCTION: 0x0041DF70
void __cdecl FUN_0041DF70(int unused, char* message)
{
    if (DAT_00BF1DE8 == 1 && *message != '\n') {
        __time64_t now;
        _time64(&now);
        char* t = asctime(_localtime64(&now)) + 11;
        t[strlen(t) - 5] = 0;
        printf("%s: %s", t, message);
    } else {
        printf("%s", message);
    }
    int n = strlen(message) - 1;
    if (n > 0 && message[n] == '\n') DAT_00BF1DE8 = 1;
    else DAT_00BF1DE8 = 0;
}
