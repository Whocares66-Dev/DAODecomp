#include <stdarg.h>
struct NetCrit;
namespace DirtySDK { void NetCritEnter(NetCrit*); void NetCritLeave(NetCrit*); }
struct FUN_0041DDF0_context {
    int unk0;
    void (__cdecl *unk4)(int, char*);
    int unk8;
    int unkC;
    char* unk10;
    unsigned unk14;
    char unk18[1];
    void FUN_0041DDF0(unsigned);
};
extern "C" int __cdecl vsprintf(char*, const char*, va_list);
// Formats a message into a protected buffer and invokes its callback.
// FUNCTION: 0x0041DEA0
void FUN_0041DEA0(FUN_0041DDF0_context* ctx, unsigned size, const char* format, ...) {
    if (ctx->unk4) {
        DirtySDK::NetCritEnter((NetCrit*)ctx->unk18);
        if (size > ctx->unk14 || !ctx->unk10) ctx->FUN_0041DDF0(size);
        va_list args;
        va_start(args, format);
        vsprintf(ctx->unk10, format, args);
        ctx->unk4(ctx->unkC, ctx->unk10);
        DirtySDK::NetCritLeave((NetCrit*)ctx->unk18);
    }
}
