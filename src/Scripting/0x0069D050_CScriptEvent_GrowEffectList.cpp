extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int n);
    void resize(unsigned int n);
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (((int)last - (int)first) >> 2); }
    T& CheckedAt(unsigned int i) { if (!(i < Size())) _invalid_parameter_noinfo(); return first[i]; }
    T& At(unsigned int i) { if (i < Size()) return CheckedAt(i); return s_default; }
};
}

class CScriptEvent {
public:
    int pad0[0x13];
    ECBase::ECDynArray<void*>* attachedPointers;
    void GrowEffectList(unsigned int count);
};

// FUNCTION: 0x0069D050
void CScriptEvent::GrowEffectList(unsigned int count)
{
    unsigned int uVar3 = 0;
    ECBase::ECDynArray<void*>* pEVar1;
    if (attachedPointers == 0) {
        attachedPointers = new ECBase::ECDynArray<void*>(0);
    }
    pEVar1 = attachedPointers;
    if (pEVar1 != 0) {
        if (pEVar1->first != 0) {
            uVar3 = pEVar1->Size();
        }
        pEVar1->resize(count);
        for (; (int)uVar3 < (int)count; uVar3 = uVar3 + 1) {
            pEVar1 = attachedPointers;
            pEVar1->At(uVar3) = 0;
        }
    }
}
