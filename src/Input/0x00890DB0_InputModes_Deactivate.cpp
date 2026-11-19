void __cdecl _invalid_parameter_noinfo();

class InputModes {
public:
    void Deactivate(int* slot, void* name);
    int* FindName(int* out, void* name);
    void* GroupAt(void* name);

    int unk0;
    int unk4;
    int pad8[(0xb0 - 8) / 4];
};

// FUNCTION: 0x00890DB0
void InputModes::Deactivate(int* slot, void* name)
{
    int iVar1 = unk4;
    int local[2];
    int* p = FindName((int*)local, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != iVar1) {
        void* g = GroupAt(name);
        if (*(void**)((char*)this + *slot * 4 + 0xb0) == g) {
            *(void**)((char*)this + *slot * 4 + 0xb0) = 0;
        }
    }
}
