#include "../../include/GFxInitImportActions.h"

typedef int (__thiscall *VirtualFunction)(int*);

// Reads imported assets and registers their initialization action.
// FUNCTION: 0x00912FD0
void __stdcall GFxInitImportActions::FUN_00912FD0(GFxLoadProcess* context, int* tag)
{
    GFxStream* stream = context->GetStream();
    char* url = stream->FUN_009169A0();
    int count = stream->Read16();
    const char* format = *tag != 0x47 ? "  importAssets: SourceUrl = %s, count = %d\n"
                                      : "  importAssets2: SourceUrl = %s, count = %d\n";
    FUN_009105E0(context->log, format, url, count);
    if (*tag == 0x47)
        context->GetStream()->Read16();

    Block* block = FUN_00912F70(context);
    block->unk10 = context->allocator->unk74;
    block->sourceUrl.FUN_0090F6E0(url);
    if (count > 0) {
        int remaining = count;
        stream->unk15 = 0;
        for (;;) {
            unsigned short id = stream->ReadBuffered16();
            char* name = stream->FUN_009169A0();
            FUN_009105E0(context->log, "  import: id = %d, name = %s\n", id, name);
            ResourceId key(id);
            ResourceHandle h = context->allocator->FUN_0091BC00(key);
            block->entries.Push(name, id, h.index);
            GMemory::Free(name);
            h.Release();
            if (--remaining == 0)
                break;
            stream->unk15 = 0;
        }
    }

    context->FUN_0091ECC0(block);
    GMemory::Free(url);
    void* mem = context->allocator->pool.Allocate(sizeof(GFxInitImportActions));
    GFxInitImportActions* action = 0;
    if (mem)
        action = new (mem) GFxInitImportActions;
    action->index = block->index;
    context->actions.Push(action);
}

// Passes the object's virtual result and a zero flag to the import action helper.
// FUNCTION: 0x00918700
void GFxInitImportActions::NoOp_4(void* param)
{
    int* p = (int*)param;
    FUN_00917F50(p, ((VirtualFunction*)*p)[18](p), 0);
}
