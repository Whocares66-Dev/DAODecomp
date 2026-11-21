#include <string.h>
#include <stddef.h>
#include <stdarg.h>
struct GFxLogTarget { virtual void unk0(); virtual void Log(int, const char*, va_list); };
struct GFxLogState { int unk0; GFxLogTarget* target; char unk8[2]; char unkA; char unkB; const char* unkC; };
class GFxHolder { public: char pad0[0xa4]; GFxLogState* state; GFxLogTarget* Forward(); };
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
// Forwards a warning to the configured log target, adding the context when present.
// FUNCTION: 0x00933510
void FUN_00933510(GFxHolder* holder, const char* text, ...) {
    char buffer[256];
    va_list args;
    va_start(args, text);
    GFxLogState* state = holder->state;
    if (state) {
        if (state->target) {
            if (state->unkA) {
                strcpy_s(buffer, 256, text);
                if (buffer[strlen(buffer)-1] == '\n') buffer[strlen(buffer)-1] = 0;
                FUN_0090B0D0(buffer, 256, "%s : %s\n", buffer, state->unkC);
                state->target->Log(0x21, buffer, args);
            } else state->target->Log(0x21, text, args);
        }
    } else if (holder->Forward()) holder->Forward()->Log(0x21, text, args);
    va_end(args);
}
