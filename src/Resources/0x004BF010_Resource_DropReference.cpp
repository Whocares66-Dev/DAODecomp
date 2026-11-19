// Candidate for 0x004BF010 Resource::DropReference. Check: python tools/daocheck.py <this file>

class Resource {
public:
    void FreeWhenUnused();
    char pad0[0x38];
    unsigned short unk38;  // +0x38
    void DropReference();
};

// FUNCTION: 0x004BF010
void Resource::DropReference() {
    if (unk38 > 0) {
        unk38 = unk38 - 1;
    }
    if (unk38 == 0) {
        FreeWhenUnused();
    }
}
