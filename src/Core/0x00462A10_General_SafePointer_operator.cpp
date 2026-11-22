#include "General/SafePointerList.h"

namespace General {

// Copy-assignment specialization with the pointer and weak-reference flag.
template<>
class SafePointer<void> {
public:
    int unk0;
    unsigned char unk4;
    SafePointer& operator=(const SafePointer& source);
};

}

// FUNCTION: 0x00462A10
General::SafePointer<void>& General::SafePointer<void>::operator=(const SafePointer& source)
{
    if (&source != this) {
        if (unk0 != 0) {
            ((SafePointerList<void>*)unk0)->RemoveReference(this, unk4);
        }
        unk4 = source.unk4;
        void* target = (void*)source.unk0;
        unk0 = (int)target;
        if (target != 0) {
            ((SafePointerList<void>*)target)->AddReference(this, unk4);
        }
    }
    return *this;
}
