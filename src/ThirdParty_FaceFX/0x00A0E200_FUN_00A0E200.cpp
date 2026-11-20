struct IndexData {
    int* values;
    int unk4;
    unsigned count;
};
struct FaceFxArray {
    char pad0[0x28];
    IndexData* data;
    int FUN_00A0E200(unsigned index);
};
// FUNCTION: 0x00A0E200
int FaceFxArray::FUN_00A0E200(unsigned index) {
    if (index != 0xffffffff && index < data->count)
        return data->values[index];
    return 0;
}
