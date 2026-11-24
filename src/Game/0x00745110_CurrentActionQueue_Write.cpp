// The adopted headers carry different partial declarations of shared helper types.
#include "SubAction.h"
#include "Command.h"
#include <new>
#include <utility>
// The queue cursor (node, owner and a flag): its constructor is a function of its own in the exe.
template<> std::pair<int[2], bool>::pair();

namespace ECBase {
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
    {
        bool keep = false;
        Gff4::Handle ref = ((Gff4::BlockRef*)gffStruct)->GetReferenceField(0x4150);
        if (command != 0) {
            ((Gff4::BlockRef*)&ref)->AllocateReferenced();
            Gff4::Handle resolved = ((Gff4::BlockRef*)&ref)->ResolveReference();
            if (resolved.block != 0) {
                keep = command->Write(0, 0, *(Gff4::BlockRef*)&resolved) != 0;
            }
        }
        if (!keep) {
            ((Gff4::BlockRef*)&ref)->SetReferenceNull();
        }
    }
    Gff4::BlockRef list;
    Gff4::BlockRef out;
    ((Gff4::BlockRef*)gffStruct)->GetStructListField(&list, 0x415a);
    if (list.block != 0) {
        unsigned int n = subActions.GetDword_0x8();
        list.ResizeList(n);
        if (subActions.count != 0) {
            unsigned int idx = 0;
            Gff4::BlockRef element(0, 0, Gff4::TypeWord(0));
            std::pair<int[2], bool> it;
            SubAction* sa = *(SubAction**)subActions.ListFrontOrDefault(&it);
            while (it.second == true) {
                element = *(Gff4::BlockRef*)list.GetStructListElement(&out, idx);
                if (element.block != 0) {
                    sa->Write(&element);
                }
                sa = *(SubAction**)subActions.GetNext_0xC(&it);
                idx++;
            }
        }
    }
}
