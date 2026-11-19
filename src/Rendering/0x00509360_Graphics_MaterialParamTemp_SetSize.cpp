// Candidate for 0x00509360 Graphics::MaterialParamTemp::SetSize.

class String {
public:
    int WideToLongSigned();   // called with the argument in ecx, no stack args
};

namespace Graphics {
class MaterialParamTemp {
public:
    int pad0[0x17];                // 0x00..0x5B
    int size;                      // 0x5C
    void SetSize(const void* value);
};
}

// FUNCTION: 0x00509360
void Graphics::MaterialParamTemp::SetSize(const void* value)
{
    size = reinterpret_cast<String*>(const_cast<void*>(value))->WideToLongSigned();
}
