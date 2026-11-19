class ECMemory {
public:
    static void Free(void* p);
};

namespace GraphicsStructures {
class Array {
public:
    int unk0, unk4, unk8;
    void SetCapacity(unsigned int n);
    void SetSize(unsigned int count);
};
}

// FUNCTION: 0x0053F250
void GraphicsStructures::Array::SetSize(unsigned int count)
{
    if (count == 0) {
        if (unk0 != 0) {
            ECMemory::Free((void*)unk0);
            unk0 = 0;
            unk8 = 0;
            unk4 = 0;
            return;
        }
    } else if (count > (unsigned int)unk8) {
        SetCapacity(count);
    }
    unk4 = count;
}
