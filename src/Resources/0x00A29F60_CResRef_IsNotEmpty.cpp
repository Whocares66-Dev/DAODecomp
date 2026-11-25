// Candidate for 0x00A29F60 CResRef::IsNotEmpty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21;
    bool IsNotEmpty() const;
};

// FUNCTION: 0x00A29F60
bool CResRef::IsNotEmpty() const {
    return unk21 != 0;
}
