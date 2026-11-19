// Candidate for 0x0054F6E0 GraphicsStructures::Object::SetByte_0xEF. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    void SetByte_0xEF(const unsigned char* value);
private:
    int pad0[0xEC / 4];
    unsigned char unkEC;
    unsigned char unkED;
    unsigned char unkEE;
    unsigned char flagEF;
};
}

// FUNCTION: 0x0054F6E0
void GraphicsStructures::Object::SetByte_0xEF(const unsigned char* value)
{
    flagEF = *value;
}
