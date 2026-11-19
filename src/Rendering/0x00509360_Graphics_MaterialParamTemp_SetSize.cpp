// Candidate for 0x00509360 Graphics::MaterialParamTemp::SetSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ScriptBackend {
public:
    int ForScript_StringToInt();   // called with the argument in ecx, no stack args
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
    size = reinterpret_cast<ScriptBackend*>(const_cast<void*>(value))->ForScript_StringToInt();
}
