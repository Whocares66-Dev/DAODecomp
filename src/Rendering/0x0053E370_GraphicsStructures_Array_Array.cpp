class ECMemory {
public:
    static void Free(void* p);
};

namespace GraphicsStructures {
class Array {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x0053E370
GraphicsStructures::Array::~Array()
{
    if (unk0 != 0) {
        ECMemory::Free((void*)unk0);
    }
}
