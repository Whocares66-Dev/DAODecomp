class CVirtualMachineStack {
public:
    char pad0[0xC];
    int* tags;
    int* values;
    void SetCellType(int type, int index);
};

// FUNCTION: 0x00A2D090
void CVirtualMachineStack::SetCellType(int type, int index)
{
    this->tags[index] = type;
    if (type == 5 || type == 0x60) goto zc;
    if ((unsigned)(type - 0x10) <= 9) goto ze;
    if (type >= 0x40 && type <= 0x59) goto zc;
    if (type == 0x44) goto zc;
    if (type == 3) goto ze;
    if (type == 4) {
        ((float*)this->values)[index] = 0.0f;
        return;
    }
    if (type == 6) {
        this->values[index] = -1;
    }
    return;
zc:
    this->values[index] = 0;
    return;
ze:
    this->values[index] = 0;
    return;
}
