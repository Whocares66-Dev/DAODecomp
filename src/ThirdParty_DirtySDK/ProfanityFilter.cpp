// TOOLCHAIN: rtm
#include "DirtySDK/ProfanityFilter.h"
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Util.h"
#include <string.h>
#include <stddef.h>

namespace DirtySDK
{
int ds_stricmp(const char *, const char *);
}

namespace DirtySDK
{
int ds_snzprintf(char *, int, const char *, ...);
}

// Cancels an active filter slot, notifying the callback with type 3 and
// clearing active.
// FUNCTION: 0x00A1DF90
static inline void FUN_00A1DF90(int index, PfltContext *ctx)
{
    if (index < 2)
    {
        PfltEntry *entry = &ctx->entries[index];
        if (entry->active)
        {
            if (ctx->callback)
            {
                PfltEvent event;
                memset(&event, 0, sizeof(event));
                event.value = entry->value;
                event.type = 3;
                ctx->callback(ctx, &event, ctx->userData);
            }
            entry->active = 0;
        }
    }
}

// Forwards allocation of a zeroed DirtySDK object.
// FUNCTION: 0x00A1DFE0
PfltContext *FUN_00A1DFE0()
{
    int group = DirtySDK::DirtyMemGroupQuery();
    PfltContext *result = (PfltContext *)FESL::Alloc(sizeof(PfltContext), 'pflt', group);
    if (result == 0)
        return 0;
    memset(result, 0, 0x3c);
    result->memGroup = group;
    result->replacement[0] = 0;
    return result;
}

// Finds an available slot and starts its request through the callback.
// FUNCTION: 0x00A1E020
int FUN_00A1E020(PfltContext *context, int value, int *out)
{
    int i = 0;
    PfltEntry *slot = context->entries;
    do
    {
        if (!slot->active)
        {
            PfltCallback callback = context->callback;
            if (callback)
            {
                PfltEvent request;
                memset(&request, 0, sizeof(request));
                request.extra = value;
                request.type = 1;
                int result = callback(context, &request, context->userData);
                slot->value = result;
                if (result < 0)
                    return result;
            }
            else
            {
                slot->count = 1;
            }
            slot->active = 1;
            *out = i;
            return -1;
        }
        ++i;
        ++slot;
    } while (i < 2);
    return -2;
}

// Clears an active entry, invoking the callback or decrementing its count.
// FUNCTION: 0x00A1E0B0
int __cdecl FUN_00A1E0B0(PfltContext *ctx, unsigned index)
{
    if (index >= 2)
        return -3;
    PfltEntry *entry = &ctx->entries[index];
    if (!entry->active)
        return -3;
    int(__cdecl * callback)(PfltContext *, PfltEvent *, int) = ctx->callback;
    if (callback)
    {
        PfltEvent event;
        memset(&event, 0, sizeof(event));
        event.value = entry->value;
        event.type = 2;
        int result = callback(ctx, &event, ctx->userData);
        if (result < 0)
            return result;
        entry->active = 0;
        return result;
    }
    if (!entry->count)
    {
        entry->active = entry->count;
        return 0;
    }
    --entry->count;
    return -1;
}

// Cancels all filter slots (when index == -1) or a specific slot (when index <
// 2).
// FUNCTION: 0x00A1E150
void FUN_00A1E150(PfltContext *ctx, int index)
{
    if (index == -1)
    {
        for (int i = 0; i < 2; ++i)
        {
            FUN_00A1DF90(i, ctx);
        }
    }
    else if (index < 2)
    {
        FUN_00A1DF90(index, ctx);
    }
}

// Masks non-space characters or copies the stored text.
// FUNCTION: 0x00A1E1D0
void FUN_00A1E1D0(PfltContext *object, int mode, char *text)
{
    if (mode == 1)
    {
        while (*text)
        {
            *text = *text == ' ' ? ' ' : '*';
            ++text;
        }
    }
    else if (mode == 2)
    {
        if (!object->replacement[0])
            DirtySDK::ds_strnzcpy(text, "@/&!", 5);
        else
            DirtySDK::ds_strnzcpy(text, object->replacement, 32);
    }
}

// FUNCTION: 0x00A1E240
void FUN_00A1E240(PfltContext *ctx)
{
    FUN_00A1E150(ctx, -1);
    FESL::Free(ctx, 'pflt', ctx->memGroup);
}
