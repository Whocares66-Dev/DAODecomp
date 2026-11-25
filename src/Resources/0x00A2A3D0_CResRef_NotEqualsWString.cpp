// Candidate for 0x00A2A3D0 CResRef::NotEqualsWString. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CResRef {
public:
    int EqualsWString(void* wstring);
    int NotEqualsWString(void* wstring);
};

// FUNCTION: 0x00A2A3D0
int CResRef::NotEqualsWString(void* wstring) {
    return EqualsWString(wstring) == 0;
}
