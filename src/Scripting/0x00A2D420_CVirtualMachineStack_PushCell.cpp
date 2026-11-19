class CVirtualMachine;

void* operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

class CVirtualMachineStack {
public:
    int sp;
    int unk04;
    int capacity;
    int* tags;
    int* values;
    void PushCell(int tag);
    void SetCellType(int type, int index);
};

// FUNCTION: 0x00A2D420
void CVirtualMachineStack::PushCell(int tag)
{
    if (this->sp == this->capacity) {
        this->capacity += 0x100;
        int* dst = new int[this->capacity];
        int* dst2 = new int[this->capacity];
        if (this->sp != 0) {
            memcpy(dst, this->values, this->sp * 4);
            memcpy(dst2, this->tags, this->sp * 4);
        }
        if (this->tags != 0) {
            operator_delete(this->tags);
        }
        if (this->values != 0) {
            operator_delete(this->values);
        }
        this->values = dst;
        this->tags = dst2;
    }
    if (this->sp >= 0) {
        this->SetCellType(tag, this->sp);
        this->sp++;
    }
}
