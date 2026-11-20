struct ScaleformData { int unk0; unsigned flags; };
struct ScaleformObject {
    ScaleformData* data;
    int FUN_009520E0(void* key, unsigned mask);
    void* FUN_00955B90(void* key);
};
// FUNCTION: 0x00955B90
void* ScaleformObject::FUN_00955B90(void* key) {
    ScaleformData* data = this->data;
    if (data != 0) {
        int index = FUN_009520E0(key, *(unsigned*)((*(int**)key) + 4) & data->flags);
        if (index >= 0) {
            void* entry = (char*)data + 0xc + index * 0x1c;
            if (entry != 0) return (char*)entry + 4;
        }
    }
    return 0;
}
