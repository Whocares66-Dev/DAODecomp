// Candidate for 0x006042C0 CGameObject::ReadFields. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CGameObject {
public:
    int ReadFields(void* a1, void* a2, void* a3);
};

// FUNCTION: 0x006042C0
int CGameObject::ReadFields(void* a1, void* a2, void* a3) {
    return 1;
}
