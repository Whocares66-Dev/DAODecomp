#include <string.h>
#include <stddef.h>
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
// Formats a message and forwards it to the configured log target.
// FUNCTION: 0x0092FDD0
void FUN_0092FDD0(char* state, const char* text, ...) {
    char buffer[256];
    void* target = *(void**)(state + 4);
    if (target) {
        if (state[10]) {
            strcpy_s(buffer, 256, text);
            if (buffer[strlen(buffer)-1] == '\n') buffer[strlen(buffer)-1] = 0;
            FUN_0090B0D0(buffer, 256, "%s : %s\n", buffer, *(char**)(state+12));
            target = *(void**)(state + 4);
            (*(void (__thiscall **)(void*, int, const char*, void*))(*(char**)target + 4))(target, 32, buffer, &text+1);
        } else {
            (*(void (__thiscall **)(void*, int, const char*, void*))(*(char**)target + 4))(target, 32, text, &text+1);
        }
    }
}
