#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace std {
template<> basic_string<unsigned short>::basic_string();
template<> basic_string<unsigned short>::~basic_string();
template<> basic_string<unsigned short>& basic_string<unsigned short>::operator=(const basic_string<unsigned short>&);
}

namespace ECMemory {
    void __cdecl Free(void* p);
}

class ScriptDebugger {
public:
    int AllocVariableSlot();
private:
    char pad0[0x7c];
    int count;
    int* flagsA;
    int* unk84;
    int* flagsB;
    int* slots;
    std::basic_string<unsigned short>* names90;
    std::basic_string<unsigned short>* types;
    std::basic_string<unsigned short>* names98;
    std::basic_string<unsigned short>* unk9c;
};

// FUNCTION: 0x00A3D690
int ScriptDebugger::AllocVariableSlot()
{
    int oldCount = count;
    int i = 0;
    for (; i < oldCount; i++) {
        if (flagsA[i] == 1)
            return i;
    }
    int n = oldCount + 0x20;
    int* a = new int[n];
    int* b = new int[n];
    int* c = new int[n];
    int* d = new int[n];
    std::basic_string<unsigned short>* w1 = new std::basic_string<unsigned short>[n];
    std::basic_string<unsigned short>* w2 = new std::basic_string<unsigned short>[n];
    std::basic_string<unsigned short>* w3 = new std::basic_string<unsigned short>[n];
    std::basic_string<unsigned short>* w4 = new std::basic_string<unsigned short>[n];
    for (i = 0; i < count; i++) {
        a[i] = flagsA[i];
        b[i] = unk84[i];
        c[i] = flagsB[i];
        d[i] = slots[i];
        w1[i] = names90[i];
        w2[i] = types[i];
        w3[i] = names98[i];
        w4[i] = unk9c[i];
    }
    for (i = count; i < n; i++) {
        a[i] = 1;
        b[i] = 0;
        c[i] = 0;
        d[i] = -1;
        ((ECBase::ECString*)&w1[i])->Assign(L"");
        ((ECBase::ECString*)&w2[i])->Assign(L"");
        ((ECBase::ECString*)&w3[i])->Assign(L"");
        ((ECBase::ECString*)&w4[i])->Assign(L"");
    }
    if (flagsA) ECMemory::Free(flagsA);
    if (unk84) ECMemory::Free(unk84);
    if (flagsB) ECMemory::Free(flagsB);
    if (slots) ECMemory::Free(slots);
    if (names90) delete[] names90;
    if (types) delete[] types;
    if (names98) delete[] names98;
    if (unk9c) delete[] unk9c;
    count = n;
    flagsA = a;
    unk84 = b;
    flagsB = c;
    slots = d;
    names90 = w1;
    types = w2;
    names98 = w3;
    unk9c = w4;
    return oldCount;
}
