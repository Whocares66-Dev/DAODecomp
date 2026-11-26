#include <string.h>

struct PfltEntry {
    unsigned char count;
    unsigned char active;
    short pad;
    int value;
};

struct PfltEvent {
    int value;
    int type;
    int extra;
};

struct PfltContext {
    int unk0;
    int (__cdecl *callback)(PfltContext*, PfltEvent*, int);
    int unk8;
    char padC[0x20];
    PfltEntry entries[2];
};

static inline void FUN_00A1DF90(int index, PfltContext* ctx) {
    if (index < 2) {
        PfltEntry* entry = &ctx->entries[index];
        if (entry->active) {
            if (ctx->callback) {
                PfltEvent event;
                memset(&event, 0, sizeof(event));
                event.value = entry->value;
                event.type = 3;
                ctx->callback(ctx, &event, ctx->unk8);
            }
            entry->active = 0;
        }
    }
}

// Cancels all filter slots (when index == -1) or a specific slot (when index < 2).
// FUNCTION: 0x00A1E150
void FUN_00A1E150(PfltContext* ctx, int index) {
    if (index == -1) {
        for (int i = 0; i < 2; ++i) {
            FUN_00A1DF90(i, ctx);
        }
    } else if (index < 2) {
        FUN_00A1DF90(index, ctx);
    }
}
