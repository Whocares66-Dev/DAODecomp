// Candidate for 0x008740A0 Graphics::Shader::GetParameterByName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class ShaderConstantTable {
public:
    void* FindParameterByName(const char* name);
};
}

namespace Graphics {
class Shader {
public:
    void* GetParameterByName(const char* name);
private:
    int pad0[10];                              // 0x00..0x27
    D3DDriver::ShaderConstantTable constants;  // 0x28
};
}

// FUNCTION: 0x008740A0
void* Graphics::Shader::GetParameterByName(const char* name)
{
    return constants.FindParameterByName(name);
}
