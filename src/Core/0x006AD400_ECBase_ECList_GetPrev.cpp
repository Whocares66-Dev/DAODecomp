void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECList {
public:
    int unk0;
    int* unk4;
    int unk8;
    int unkC;
    void* GetPrev(void* cursor);
};
}

// FUNCTION: 0x006AD400
void* ECBase::ECList::GetPrev(void* cursor)
{
    int* it = (int*)cursor;
    if (*(unsigned char*)(it + 2) != 0) {
        int iVar1 = *unk4;
        if (it[0] == 0 || it[0] != (int)this) {
            _invalid_parameter_noinfo();
        }
        if (it[1] == iVar1) {
            *(unsigned char*)(it + 2) = 0;
        } else {
            if (it[0] == 0) {
                _invalid_parameter_noinfo();
            }
            int* np = (int*)it[1];
            it[1] = np[1];
            if (it[1] == *(int*)(it[0] + 4)) {
                _invalid_parameter_noinfo();
            }
            if (it[0] == 0) {
                _invalid_parameter_noinfo();
            }
            if (it[1] == *(int*)(it[0] + 4)) {
                _invalid_parameter_noinfo();
            }
            return (char*)it[1] + 8;
        }
    }
    return (char*)this + 0xc;
}
