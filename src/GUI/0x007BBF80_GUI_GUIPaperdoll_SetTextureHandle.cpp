// Candidate for 0x007BBF80 GUI::GUIPaperdoll::SetTextureHandle.

#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    int unk0;
    int unk4;
    void MakeWeak();
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace SmartData {
class SmartObject {
public:
    char pad0[0x78];
};
}

namespace GUI {
// keeps its own GUIPaperdoll: C2039 'SetTextureHandle' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll : public SmartData::SmartObject {
public:
    void SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr);
    ResourceHandle field_0x78;
};
}

// FUNCTION: 0x007BBF80
void GUI::GUIPaperdoll::SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr)
{
    if (field_0x78.target != 0) {
        reinterpret_cast<Multithreading::SynchSafePointer<int>*>(&field_0x78)->MakeWeak();
    }
    field_0x78.operator=(*reinterpret_cast<const ResourceHandle*>(&handlePtr));
}
