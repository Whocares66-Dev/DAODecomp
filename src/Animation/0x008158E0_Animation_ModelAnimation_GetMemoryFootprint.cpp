#include "Resources.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
unsigned __fastcall GetVectorByteSize_0x8(const SynchSafePointerListBase* holders);
}

namespace Animation {
class ModelAnimation {
public:
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
private:
    int pad0;
    int* unk4;
    char pad1[0x18];
    int unk20;
    char pad2[0x10];
    int unk34;
    char pad3[0x14];
    int unk4C;
};
}

// FUNCTION: 0x008158E0
void Animation::ModelAnimation::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    *bytes = 0;
    *other = 0;
    int* q = unk4;
    Multithreading::SynchSafePointerListBase* s = reinterpret_cast<Multithreading::SynchSafePointerListBase*>(reinterpret_cast<char*>(this) + 4 + q[1]);
    *bytes = *bytes + Multithreading::GetVectorByteSize_0x8(s) + 0x88;
    *bytes = *bytes + unk20 * 2;
    if (unk34 != 0) {
        Resources* r = reinterpret_cast<Resources*>(&unk34);
        *bytes = *bytes + r->Size();
    }
    Resources* r2 = reinterpret_cast<Resources*>(reinterpret_cast<char*>(this) + 0x30);
    *bytes = *bytes + r2->Size();
    *bytes = unk4C * 0x20 + *bytes;
}
