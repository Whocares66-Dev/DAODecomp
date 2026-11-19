class CVirtualMachineStack {
public:
    int sp;
    int unk04;
    int unk08;
    int* tags;
    int* values;
    void ClearCell(int index);
    void Clear();
};

void __cdecl Free(void* p);

// FUNCTION: 0x00A2F330
void CVirtualMachineStack::Clear()
{
    if (this->tags != 0 && this->values != 0) {
        int index = this->sp;
        while (index = index - 1, index >= 0) {
            this->ClearCell(index);
        }
    }
    this->unk04 = 0;
    this->sp = 0;
    this->unk08 = 0;
    if (this->tags != 0) {
        Free(this->tags);
        this->tags = 0;
    }
    if (this->values != 0) {
        Free(this->values);
        this->values = 0;
    }
}
