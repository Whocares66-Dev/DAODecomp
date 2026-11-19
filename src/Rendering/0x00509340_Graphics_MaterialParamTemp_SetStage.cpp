class String {
public:
    int WideToLongSigned();   // called with the argument in ecx, no stack args
};

namespace Graphics {
class MaterialParamTemp {
public:
    int pad0[0x26];                // 0x00..0x97
    unsigned short stage;          // 0x98
    void SetStage(const void* value);
};
}

// FUNCTION: 0x00509340
void Graphics::MaterialParamTemp::SetStage(const void* value)
{
    stage = (unsigned short)reinterpret_cast<String*>(const_cast<void*>(value))->WideToLongSigned();
}
