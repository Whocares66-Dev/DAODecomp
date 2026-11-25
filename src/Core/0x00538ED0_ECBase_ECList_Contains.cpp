// Candidate for 0x00538ED0 ECBase::ECList<?>::Contains.

namespace std {
    int* find(void* out, void* first, int firstVal, void* last, void* last2, void* value);
}
void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECList {
public:
    int unk0;
    int* unk4;
    int unk8;
    int unkC;
    bool Contains(void* value);
};
}

// FUNCTION: 0x00538ED0
bool ECBase::ECList::Contains(void* value)
{
    int* puVar1;
    int* piVar2;
    int it[2];
    if (unk8 == 0) {
        return false;
    }
    puVar1 = unk4;
    int firstVal = *puVar1;
    piVar2 = std::find(it, this, firstVal, this, puVar1, value);
    if (*piVar2 == 0 || (void*)*piVar2 != this) {
        _invalid_parameter_noinfo();
    }
    return (int*)piVar2[1] != puVar1;
}
