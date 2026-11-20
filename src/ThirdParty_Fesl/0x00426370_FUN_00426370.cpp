// Candidate for 0x00426370 FUN_00426370. Check: python tools/daocheck.py <this file>
// Initializes the Fesl object's embedded polymorphic subobject and state fields.
extern void* DAT_00AE1A28;

class FeslObject {
public:
    FeslObject();
    unsigned char b0;
    char pad1[0x1f];
    int m20;
    unsigned char m24;
    char pad2[0x1f];
    void* v44;
    int m48;
    unsigned char m4c;
    char pad3[0x1f];
    unsigned char m6c;
    char pad4[0x1f];
    int m8c;
};

// FUNCTION: 0x00426370
FeslObject::FeslObject() {
    v44 = &DAT_00AE1A28;
    m4c = 0;
    m6c = 0;
    m8c = 0;
    m48 = 0;
    b0 = 0;
    m20 = -1;
    m24 = 0;
}
