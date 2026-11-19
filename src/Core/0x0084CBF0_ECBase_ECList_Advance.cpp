void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECList {
public:
    int unk0;
    int* unk4;
    int unk8;
    int unkC;
    void Advance(int* it);
};
}

// FUNCTION: 0x0084CBF0
void ECBase::ECList::Advance(int* param_1)
{
    if (*(unsigned char*)(param_1 + 2) != 0) {
        if (*param_1 == 0) {
            _invalid_parameter_noinfo();
        }
        if (param_1[1] == *(int*)(*param_1 + 4)) {
            _invalid_parameter_noinfo();
        }
        int* np = (int*)param_1[1];
        param_1[1] = *np;
        int* head = (int*)((char*)this + 4);
        int iVar1 = head[1];
        if (*param_1 == 0 || *param_1 != (int)head) {
            _invalid_parameter_noinfo();
        }
        if (param_1[1] == iVar1) {
            *(unsigned char*)(param_1 + 2) = 0;
        }
    }
}
