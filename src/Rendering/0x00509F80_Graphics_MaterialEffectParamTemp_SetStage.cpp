// Candidate for 0x00509F80 Graphics::MaterialEffectParamTemp::SetStage.

class ScriptBackend {
public:
    unsigned short ForScript_StringToInt();
};

namespace Graphics {
class MaterialEffectParamTemp {
public:
    int pad0[0x94 / 4];
    unsigned short unk94;
    void SetStage(void* value);
};
}

// FUNCTION: 0x00509F80
void Graphics::MaterialEffectParamTemp::SetStage(void* value) {
    unsigned short r = ((ScriptBackend*)value)->ForScript_StringToInt();
    unk94 = r;
}
