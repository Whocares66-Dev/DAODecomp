class ScriptBackend {
public:
    int ForScript_StringToInt();   // called with the argument in ecx, no stack args
};

namespace Graphics {
class MaterialInternalParamTemp {
public:
    int pad0[0x10];                // 0x00..0x3F
    unsigned short stage;          // 0x40
    void SetStage(const void* value);
};
}

// FUNCTION: 0x00509DA0
void Graphics::MaterialInternalParamTemp::SetStage(const void* value)
{
    stage = (unsigned short)reinterpret_cast<ScriptBackend*>(const_cast<void*>(value))->ForScript_StringToInt();
}
