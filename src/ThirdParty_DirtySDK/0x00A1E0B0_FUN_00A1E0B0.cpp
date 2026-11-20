#include <string.h>
struct Entry { unsigned char count, active; short pad; int value; };
struct Event { int value, type, extra; };
struct Context { int unk0; int (__cdecl *callback)(Context*, Event*, int); int unk8; char padC[0x20]; Entry entries[2]; };
// Clears an active entry, invoking the callback or decrementing its count.
// FUNCTION: 0x00A1E0B0
int __cdecl FUN_00A1E0B0(Context* ctx, unsigned index) {
    if (index >= 2) return -3;
    Entry* entry = &ctx->entries[index];
    if (!entry->active) return -3;
    int (__cdecl *callback)(Context*, Event*, int) = ctx->callback;
    if (callback) {
        Event event; memset(&event, 0, sizeof(event));
        event.value = entry->value;
        event.type = 2;
        int result = callback(ctx, &event, ctx->unk8);
        if (result < 0) return result;
        entry->active = 0;
        return result;
    }
    if (!entry->count) { entry->active = entry->count; return 0; }
    --entry->count; return -1;
}


