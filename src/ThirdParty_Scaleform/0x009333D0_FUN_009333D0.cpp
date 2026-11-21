#include <string.h>
#include <stdarg.h>
#include <stddef.h>
class GFxTarget {
public:
    virtual void v00();
    virtual void Log(int, const char*, va_list);
};
struct LogState { int unk0; GFxTarget* unk4; char pad8[2]; char unkA; char padB; const char* unkC; };
class GFxHolder {
public:
    char pad0[0xa4]; LogState* unkA4;
    GFxTarget* Forward();
};
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
// Formats and forwards an error message to the active log target.
// FUNCTION: 0x009333D0
void __cdecl FUN_009333D0(GFxHolder* holder, const char* format, ...)
{
    char buf[256];
    va_list args;
    va_start(args, format);
    LogState* state = holder->unkA4;
    if (state) {
        if (state->unk4) {
            if (state->unkA) {
                strcpy_s(buf, 256, format);
                if (buf[strlen(buf)-1] == '\n')
                    buf[strlen(buf)-1] = 0;
                FUN_0090B0D0(buf, 256, "%s : %s\n", buf, state->unkC);
                state->unk4->Log(0x20, buf, args);
            } else {
                state->unk4->Log(0x20, format, args);
            }
        }
    } else if (holder->Forward()) {
        holder->Forward()->Log(0x20, format, args);
    }
    va_end(args);
}
