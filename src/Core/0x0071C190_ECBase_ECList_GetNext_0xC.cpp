void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECList {
public:
    int unk0;
    int* unk4;
    int unk8;
    int unkC;
    void* GetNext_0xC(int* it);
};
}

// FUNCTION: 0x0071C190
void* ECBase::ECList::GetNext_0xC(int* it)
{
    if (*((unsigned char*)it + 8) != 0) {
        if (*it == 0) {
            _invalid_parameter_noinfo();
        }
        if (it[1] == *(int*)(*it + 4)) {
            _invalid_parameter_noinfo();
        }
        int* np = (int*)it[1];
        it[1] = *np;
        int iVar1 = (int)unk4;
        if (*it == 0 || *it != (int)this) {
            _invalid_parameter_noinfo();
        }
        if (it[1] == iVar1) {
            *((unsigned char*)it + 8) = 0;
        } else {
            if (*it == 0) {
                _invalid_parameter_noinfo();
            }
            if (it[1] == *(int*)(*it + 4)) {
                _invalid_parameter_noinfo();
            }
            return (void*)(it[1] + 8);
        }
    }
    return (void*)((char*)this + 0xc);
}
