namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }

class FUN_00985840_Class {
public:
    int pad[6];
    void* data;
    unsigned int capacity;
    unsigned int count;
    void Append(unsigned short value);
};

// Appends one 16-bit value, growing the buffer by six elements when needed.
// FUNCTION: 0x00985840
void FUN_00985840_Class::Append(unsigned short value) {
    if (count + 6 > capacity) {
        capacity += 6;
        data = GMemory::Realloc(data, capacity * 2);
    }
    ((unsigned short*)data)[count] = value;
    count++;
}
