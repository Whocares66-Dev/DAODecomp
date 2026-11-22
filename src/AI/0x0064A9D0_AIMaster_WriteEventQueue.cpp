#include "CAIEvent.h"  // verified class header (tools/adopt.py)
namespace EventQueueSave {
namespace Gff4 {
// Local storage and queue API view; CAIEvent uses the shared header declaration.
class BlockRef {
public:
    int pad[3];
    void GetGenericListField(void* out, unsigned int id);
    void ResizeList(unsigned int count);
    void* GetGenericListElement(void* out, unsigned int index);
    void NewStructBlock(unsigned int structType);
    void* ResolveStruct(void* outHandle);
};
}
}



class AIEventList {
public:
    unsigned int GetCount();
    CAIEvent* GetNodeValue(void* node);
    void* GetFrontNode();
    void* StepForward(void** iterator);
};

struct ElemPair {
    int a;
    int b;
};

struct SaveRec {
    int a;
    int b;
    int c;
};

class AIMaster {
public:
    void WriteEventQueue(void* saveRef);
    char pad0[0x64];
    AIEventList eventQueue;
};

// FUNCTION: 0x0064A9D0
void AIMaster::WriteEventQueue(void* saveRef)
{
    void* node;
    ElemPair elem;
    ElemPair out;
    SaveRec rec;
    EventQueueSave::Gff4::BlockRef list;
    EventQueueSave::Gff4::BlockRef handle;
    unsigned int index;
    ((EventQueueSave::Gff4::BlockRef*)saveRef)->GetGenericListField(&list, 0x40f6);
    index = 0;
    elem.a = 0;
    if (list.pad[0] != 0) {
        AIEventList* q = &eventQueue;
        rec.a = 0;
        rec.b = 0;
        rec.c = 0;
        unsigned int n = q->GetCount();
        list.ResizeList(n);
        node = q->GetFrontNode();
        while (node != 0) {
            CAIEvent* ev = q->GetNodeValue(node);
            ElemPair* ep = (ElemPair*)list.GetGenericListElement(&out, index);
            elem = *ep;
            if (elem.a != 0) {
                unsigned int t = ev->GetSaveStructType();
                ((EventQueueSave::Gff4::BlockRef*)&elem)->NewStructBlock(t);
                SaveRec* sr = (SaveRec*)((EventQueueSave::Gff4::BlockRef*)&elem)->ResolveStruct(&handle);
                rec = *sr;
                if (rec.a != 0) {
                    ev->WriteToSave(&rec);
                }
            }
            q->StepForward(&node);
            index = index + 1;
        }
    }
}
