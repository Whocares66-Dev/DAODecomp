// CAIEvent.h declares only the scalar BlockRef accessors. Complete that
// declaration locally with the layout and list operations used by Load.
namespace Gff4 { class Block; }
#define GetRawDword(id, out) GetRawDword(id, out); \
    Block* block; \
    unsigned int unk4; \
    unsigned int offset; \
    BlockRef* GetGenericListField(BlockRef* result, unsigned int fieldId); \
    void* GetGenericListElement(void* result, unsigned int index); \
    unsigned int GetListCount(); \
    void* ResolveStruct(void* outHandle)
#include "CAIEvent.h"
#undef GetRawDword

class AIEventList {
public:
    void PushBack(CAIEvent* ev);
};

class AIMaster {
public:
    int Load(Gff4::BlockRef* save);
    char pad0[0x64];
    AIEventList eventQueue;
};

// FUNCTION: 0x0064AAD0
int AIMaster::Load(Gff4::BlockRef* save)
{
    int elem[2];
    int elemOut[2];
    int handle[3];
    Gff4::BlockRef list;
    int resolveOut[3];

    save->GetGenericListField(&list, 0x40f6);
    elem[0] = 0;
    handle[0] = 0;
    handle[1] = 0;
    handle[2] = 0;
    unsigned int count = list.GetListCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            int* p = (int*)list.GetGenericListElement(elemOut, index);
            elem[0] = p[0];
            elem[1] = p[1];
            if (elem[0] != 0) {
                int* h = (int*)((Gff4::BlockRef*)elem)->ResolveStruct(resolveOut);
                handle[0] = h[0];
                handle[1] = h[1];
                handle[2] = h[2];
                if (handle[0] != 0) {
                    CAIEvent* ev = new CAIEvent();
                    int ok = ev->ReadFromSave((Gff4::BlockRef*)handle);
                    if (ok == 0) {
                        delete ev;
                    } else {
                        eventQueue.PushBack(ev);
                    }
                }
            }
            index = index + 1;
        } while (index < count);
    }
    return 1;
}

