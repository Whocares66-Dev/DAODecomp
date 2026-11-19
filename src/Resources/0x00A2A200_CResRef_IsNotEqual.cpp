// Candidate for 0x00A2A200 CResRef::IsNotEqual. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CResRef {
public:
    int Equals(void* other);
    bool IsNotEqual(void* other);
};

// FUNCTION: 0x00A2A200
bool CResRef::IsNotEqual(void* other) {
    return !Equals(other);
}
