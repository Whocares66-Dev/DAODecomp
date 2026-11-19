// Candidate for 0x004BF030 Resource::AttachMemory.

class Resource {
public:
    void FreeWhenUnused();
    void ReadOnFirstUse();
    void AttachMemory(void* data, unsigned int size);
    char pad0[0x20];
    void* bytes;        // +0x20
    int unk24;          // +0x24
    int unk28;          // +0x28
    unsigned int fileSize; // +0x2C
    unsigned int length;   // +0x30
    char pad1[0x8];
    bool borrowed;      // +0x3C
};

// FUNCTION: 0x004BF030
void Resource::AttachMemory(void* data, unsigned int size) {
    FreeWhenUnused();
    this->bytes = data;
    this->length = size;
    this->fileSize = size;
    this->borrowed = true;
    ReadOnFirstUse();
    this->unk24 = 0;
}
