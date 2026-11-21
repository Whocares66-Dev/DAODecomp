class CVirtualMachine;

void* operator_new(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

class CVirtualMachineStack {
public:
    int sp;
    int bp;
    int capacity;
    int* tags;
    int* values;
    CVirtualMachine* owner;
    void Clear();
    void CopyCellValue(int sourceIndex, int destIndex, void* sourceStack);
    void SaveStack(CVirtualMachineStack* param_1, int param_2, int param_3);
};

// FUNCTION: 0x00A2FB90
void CVirtualMachineStack::SaveStack(CVirtualMachineStack* param_1, int param_2, int param_3)
{
    unsigned int uVar2;
    int* piVar3;
    int iVar1;

    this->Clear();
    param_2 = param_2 >> 2;
    param_3 = param_3 >> 2;
    this->tags = 0;
    this->values = 0;
    this->capacity = 0;
    this->bp = 0;
    this->sp = 0;
    if (param_2 == 0 && param_3 == 0) {
        param_3 = param_1->bp;
        param_2 = param_1->sp - param_3;
    }
    if (param_3 > 0x10000) {
        param_3 = 0x10000;
    } else if (param_3 < 0) {
        param_3 = 0;
    }
    iVar1 = param_1->bp;
    if (iVar1 < param_3) {
        param_3 = iVar1;
    }
    if (param_2 > 0x10000) {
        param_2 = 0x10000;
    } else if (param_2 < 0) {
        param_2 = 0;
    }
    if (iVar1 < param_3) {
        param_3 = iVar1;
    }
    int total = param_2;
    total += param_3;
    if (total != 0) {
        int cap = total + 0x10;
        this->tags = new int[cap];
        this->values = new int[cap];
        this->capacity = cap;
        this->sp = total;
        this->bp = param_3;
        memcpy(this->tags + param_3, (void*)((int)param_1->tags + (param_1->sp - param_2) * 4), param_2 * 4);
        memcpy(this->tags, (void*)((int)param_1->tags + (param_1->bp - param_3) * 4), param_3 * 4);
        int index = 0;
        if (0 < param_3) {
            do {
                this->CopyCellValue((param_1->bp - param_3) + index, index, param_1);
                index = index + 1;
            } while (index < param_3);
        }
        param_3 = 0;
        if (0 < param_2) {
            do {
                this->CopyCellValue((param_1->sp - param_2) + param_3, this->bp + param_3, param_1);
                param_3 = param_3 + 1;
            } while (param_3 < param_2);
        }
    }
}
