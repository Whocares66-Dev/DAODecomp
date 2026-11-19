// Candidate for 0x004BF060 Resource::GetBuffer.

class Resource {
public:
    void* GetBuffer();
    int UpdateLoadState();
    void ReadOnFirstUse();
    char pad0[0x20];
    void* bytes;        // +0x20
};

// FUNCTION: 0x004BF060
void* Resource::GetBuffer() {
    if (UpdateLoadState() == 2) {
        ReadOnFirstUse();
        if (UpdateLoadState() == 2) {
            return bytes;
        }
    }
    return 0;
}
