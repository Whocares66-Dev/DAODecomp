#include "CAIEvent.h"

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
    Gff4::Handle handle;
    Gff4::BlockRef list;

    save->GetGenericListField(&list, 0x40f6);
    elem[0] = 0;
    handle.block = 0;
    handle.unk4 = 0;
    handle.typeWord = 0;
    unsigned int count = list.GetListCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            int* p = (int*)list.GetGenericListElement(elemOut, index);
            elem[0] = p[0];
            elem[1] = p[1];
            if (elem[0] != 0) {
                handle = ((Gff4::BlockRef*)elem)->ResolveStruct();
                if (handle.block != 0) {
                    CAIEvent* ev = new CAIEvent();
                    int ok = ev->ReadFromSave((Gff4::BlockRef*)&handle);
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

