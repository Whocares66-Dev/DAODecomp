// Candidate for 0x00A581F0 CGameObject::IsOfTypeMask.

class CGameObject {
public:
    int pad0[5];
    unsigned char typeId;
    bool IsOfTypeMask(unsigned int mask);
};

// FUNCTION: 0x00A581F0
bool CGameObject::IsOfTypeMask(unsigned int mask) {
    return ((1u << (typeId - 1)) & mask) != 0;
}
