namespace GMemory { void* __stdcall Alloc(unsigned int size); }

struct AllocatedObject {
    void* FUN_0090AB80(int value);
};

struct ResultHolder {
    int pad[6];
    void* value;
};

// Allocates and initializes the object, then stores it at output offset 0x18.
// FUNCTION: 0x0090ABF0
void FUN_0090ABF0(ResultHolder* out, int value)
{
    void* p = GMemory::Alloc(0x1024);
    void* result;
    if (p != 0) {
        result = ((AllocatedObject*)p)->FUN_0090AB80(value);
    } else {
        result = 0;
    }
    out->value = result;
}
