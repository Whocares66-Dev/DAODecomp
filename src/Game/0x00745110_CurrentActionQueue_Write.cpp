// The adopted headers carry different partial declarations of shared helper types.
#define BlockRef SubActionBlockRef
#define CDataArrays SubActionDataArrays
#include "SubAction.h"
#undef CDataArrays
#undef BlockRef
#define BlockRef CommandBlockRef
#include "Command.h"
#undef BlockRef
namespace std {
template<class A, class B> struct pair { pair(); A first; B second; };
}

namespace Gff4 {
class BlockRef {
public:
    int pad[3];
    void GetReferenceField(void* out, int fieldId);
    void AllocateReferenced();
    void ResolveReference(void* out);
    void SetReferenceNull();
    void GetStructListField(void* out, unsigned int id);
    void ResizeList(int count);
    void* GetStructListElement(void* out, unsigned int index);
};
}

namespace ECBase {
struct TreeIt { int a; int b; };
class ECList {
public:
    int unk0;
    int unk4;
    int count;
    int unkC;
    unsigned int GetDword_0x8();
    void* ListFrontOrDefault(void* p);
    void* GetNext_0xC(void* it);
};
}

class CurrentActionQueue {
public:
    Command* command;
    unsigned char clearedWhileRunning;
    int running;
    ECBase::ECList subActions;
    void Write(void* gffStruct);
};

// FUNCTION: 0x00745110
void CurrentActionQueue::Write(void* gffStruct)
{
    int h[3];
    {
        Gff4::BlockRef ref;
        bool keep = false;
        ((Gff4::BlockRef*)gffStruct)->GetReferenceField(&ref, 0x4150);
        if (command != 0) {
            ref.AllocateReferenced();
            ref.ResolveReference(&h[0]);
            if (h[0] != 0) {
                keep = command->Write(0, 0, *(Gff4::CommandBlockRef*)&h[0]) != 0;
            }
        }
        if (!keep) {
            ref.SetReferenceNull();
        }
    }
    Gff4::BlockRef list;
    int out[3];
    ((Gff4::BlockRef*)gffStruct)->GetStructListField(&list, 0x415a);
    if (list.pad[0] != 0) {
        unsigned int n = subActions.GetDword_0x8();
        list.ResizeList(n);
        if (subActions.count != 0) {
            unsigned int idx = 0;
            h[0] = 0;
            h[1] = 0;
            h[2] = 0;
            std::pair<ECBase::TreeIt, bool> it;
            SubAction* sa = *(SubAction**)subActions.ListFrontOrDefault(&it);
            while (it.second == true) {
                int* e = (int*)list.GetStructListElement(&out[0], idx);
                h[0] = e[0];
                h[1] = e[1];
                h[2] = e[2];
                if (h[0] != 0) {
                    sa->Write((Gff4::SubActionBlockRef*)&h[0]);
                }
                sa = *(SubAction**)subActions.GetNext_0xC(&it);
                idx++;
            }
        }
    }
}
