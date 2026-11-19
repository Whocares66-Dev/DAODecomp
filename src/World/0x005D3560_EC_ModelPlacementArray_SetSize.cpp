namespace EC {
class ModelPlacementArray {
public:
    void SetCapacity(unsigned int count);
    void SetSize(unsigned int count);
    void* base;
    int unk4;
    int unk8;
};
}

extern "C" void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (__thiscall *dtor)(void *));
void operator_delete(void* p);
void FUN_005CD610(void* self);

// FUNCTION: 0x005D3560
void EC::ModelPlacementArray::SetSize(unsigned int count)
{
    if (count == 0) {
        if (base != 0) {
            void* raw = (char*)base - 0x10;
            __ehvec_dtor(base, 0x140, *(int*)raw, (void (__thiscall *)(void*))&FUN_005CD610);
            operator_delete(raw);
            base = 0;
            unk8 = 0;
        }
    }
    else if (count > (unsigned int)unk8) {
        SetCapacity(count);
    }
    unk4 = count;
}
