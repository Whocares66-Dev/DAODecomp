#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "ResourceHandle.h"
#include <GFxFontResourceCreator.h>

// Isolate the loader header's version of GRefCountBaseImpl.
namespace LoaderHeader {
#include "GFxLoadProcess.h"
}
class GFxFont;
struct FontRefOps {
    void (__thiscall *addRef)(GFxFont*);
    void (__fastcall *release)(GFxFont*, int);
};

__forceinline FontRefOps* refOps(GFxFont* font)
{
    return *reinterpret_cast<FontRefOps**>(reinterpret_cast<char*>(font) + 8);
}

struct ResourceData {
    GFxResourceData::DataInterface* iface;
    void* value;
};
extern GFxFontResourceCreator DAT_00C17D28;
__forceinline GFxResourceData::DataInterface* fontCreator()
{
    return &DAT_00C17D28;
}

struct ResourceId {
    unsigned value;
    ResourceId(unsigned id) : value(id) {}
    ResourceId(const ResourceId& other) : value(other.value) {}
};


struct FontNode {
    unsigned id;
    GFxFont* font;
    unsigned index;
    FontNode* next;
};
struct ResourceNode {
    ResourceData data;
    unsigned index;
    ResourceNode* next;
};

class FUN_00917220 {
public:
    char* current;
    unsigned remaining;
    unsigned* head;
    void* FUN_00917640(unsigned size);
};

class GFxMovieDataDef {
public:
    struct LoadTaskData {
        char pad0[0x10];
        FUN_00917220 allocator;
        char pad1C[0x94];
        FontNode* fontHead;
        FontNode* fontTail;
        ResourceNode* resourceHead;
        ResourceNode* resourceTail;
        ResourceHandle FUN_0091BC00(ResourceId id);
    };
};
typedef GFxMovieDataDef::LoadTaskData LoadTaskData;


class GFxLoadProcessOperations : public LoaderHeader::GFxLoadProcess {
public:
    ResourceHandle* FUN_0091EAD0(ResourceHandle*, ResourceId, ResourceData*);
    ResourceHandle FUN_0091EBA0(ResourceId, GFxFont*);
};

ResourceHandle* GFxLoadProcessOperations::FUN_0091EAD0(ResourceHandle* result, ResourceId id, ResourceData* data)
{
    ResourceHandle binding = reinterpret_cast<LoadTaskData*>(unk28)->FUN_0091BC00(id);
    memcpy(result, &binding, sizeof(binding));
    LoadTaskData* pool = reinterpret_cast<LoadTaskData*>(unk28);
    FUN_00917220& allocator = pool->allocator;
    ResourceNode* entry;
    if (allocator.remaining >= sizeof(ResourceNode)) {
        entry = reinterpret_cast<ResourceNode*>(allocator.current);
        allocator.current += sizeof(ResourceNode);
        allocator.remaining -= sizeof(ResourceNode);
    } else {
        entry = static_cast<ResourceNode*>(allocator.FUN_00917640(sizeof(ResourceNode)));
    }
    if (entry) {
        entry->data.iface = 0;
        entry->data.value = 0;
        entry->next = 0;
        if (data->iface)
            data->iface->FUN_009CED30(data->value);
        if (entry->data.iface)
            entry->data.iface->FUN_0095EB50(entry->data.value);
        entry->data = *data;
        entry->index = *reinterpret_cast<unsigned*>(&result->weak);
        if (!unk2D4)
            unk2D4 = reinterpret_cast<int>(entry);
        if (pool->resourceHead)
            InterlockedExchange((LONG*)&pool->resourceTail->next, (LONG)entry);
        else
            InterlockedExchange((LONG*)&pool->resourceHead, (LONG)entry);
        pool->resourceTail = entry;
        ++unk2C4;
    }
    return result;
}

// Registers a font resource ID and appends its font and binding index to the load queue.
// FUNCTION: 0x0091EBA0
ResourceHandle GFxLoadProcessOperations::FUN_0091EBA0(ResourceId id, GFxFont* font)
{
    ResourceHandle result;
    fontCreator()->FUN_009CED30(font);
    ResourceData data;
    data.iface = &DAT_00C17D28;
    data.value = font;
    FUN_0091EAD0(&result, id, &data);
    LoadTaskData* __restrict owner = reinterpret_cast<LoadTaskData*>(unk28);
    FUN_00917220* allocator = &owner->allocator;
    FontNode* node;
    if (allocator->remaining >= sizeof(FontNode)) {
        node = reinterpret_cast<FontNode*>(allocator->current);
        allocator->current += sizeof(FontNode);
        allocator->remaining -= sizeof(FontNode);
    } else {
        node = static_cast<FontNode*>(allocator->FUN_00917640(sizeof(FontNode)));
    }
    if (node) {
        node->id = 0x40000;
        node->font = 0;
        node->index = 0;
        node->next = 0;
        LoadTaskData* pool = reinterpret_cast<LoadTaskData*>(unk28);
        node->id = id.value;
        if (font)
            refOps(font)->addRef(font);
        if (node->font)
            refOps(node->font)->release(node->font, 0);
        node->font = font;
        node->index = *reinterpret_cast<unsigned*>(&result.weak);
        if (!unk2DC)
            unk2DC = reinterpret_cast<int>(node);
        if (pool->fontHead)
            InterlockedExchange((LONG*)&pool->fontTail->next, (LONG)node);
        else
            InterlockedExchange((LONG*)&pool->fontHead, (LONG)node);
        LoadTaskData* destination = reinterpret_cast<LoadTaskData* volatile&>(pool);
        destination->fontTail = node;
        ++unk2C8;
    }
    data.iface->FUN_0095EB50(data.value);
    return result;
}
