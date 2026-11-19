// Candidate for 0x00509340 Graphics::MaterialParamTemp::SetStage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ScriptBackend {
public:
    int ForScript_StringToInt();   // called with the argument in ecx, no stack args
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
    stage = (unsigned short)reinterpret_cast<ScriptBackend*>(const_cast<void*>(value))->ForScript_StringToInt();
}
