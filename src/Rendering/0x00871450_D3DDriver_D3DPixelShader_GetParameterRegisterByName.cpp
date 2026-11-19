namespace D3DDriver {
class ShaderConstantTable {
public:
    void* FindParameterByName(const char* name);
};

class D3DPixelShader {
public:
    int GetParameterRegisterByName(const char* name);
    int pad0[10];
    ShaderConstantTable constants;
    int pad1[8];
    void* device;
};
}

// FUNCTION: 0x00871450
int D3DDriver::D3DPixelShader::GetParameterRegisterByName(const char* name)
{
    void* p = constants.FindParameterByName(name);
    if (p == 0) {
        return -1;
    }
    return *(int*)((char*)p + 0x20);
}
