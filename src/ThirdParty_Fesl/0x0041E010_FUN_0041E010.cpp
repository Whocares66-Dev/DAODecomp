#include <stdio.h>
#include <string.h>
// Builds a slash-separated string from up to three consecutive components.
// FUNCTION: 0x0041E010
void __fastcall FUN_0041E010(char* p, void*, char* out)
{
    struct { int data[9]; } storage;
    char* buf = (char*)&storage;
    *out = 0;
    if (*p) {
        sprintf(buf, "/%s", p);
        strcat(out, buf);
        if (p[0x21]) {
            sprintf(buf, "/%s", p + 0x21);
            strcat(out, buf);
            if (p[0x42]) {
                sprintf(buf, "/%s", p + 0x42);
                strcat(out, buf);
            }
        }
    }
}
