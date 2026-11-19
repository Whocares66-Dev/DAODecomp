void __cdecl Free(void* p);

namespace GraphicsStructures {
class Array {
public:
    void* data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int n);
    void SetSize(unsigned int count);
};
}

// FUNCTION: 0x0053F400
void GraphicsStructures::Array::SetSize(unsigned int count)
{
    if (count == 0) {
        if (data != 0) {
            Free(data);
            data = 0;
            capacity = 0;
            size = 0;
            return;
        }
    } else if (count > capacity) {
        SetCapacity(count);
    }
    size = count;
}
