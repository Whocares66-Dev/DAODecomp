#include <string.h>
#include <stddef.h>
#include <stdarg.h>
struct GFxLogTarget { virtual void unk0(); virtual void Log(int, const char*, va_list); };
struct GFxLogState { int unk0; GFxLogTarget* target; char unk8[2]; char unkA; char unkB; const char* unkC; };
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
// Forwards a message, optionally prefixing it and removing its trailing newline.
// FUNCTION: 0x0092FED0
void FUN_0092FED0(GFxLogState* state, const char* text, ...) {
    char buffer[256];
    va_list args;
    va_start(args, text);
    if (state->target) {
        if (state->unkA) {
            strcpy_s(buffer, 256, text);
            if (buffer[strlen(buffer)-1] == '\n') buffer[strlen(buffer)-1] = 0;
            FUN_0090B0D0(buffer, 256, "%s : %s\n", buffer, state->unkC);
            state->target->Log(0x21, buffer, args);
        } else state->target->Log(0x21, text, args);
    }
    va_end(args);
}
