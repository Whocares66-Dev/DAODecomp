namespace D3DDriver {
class D3DShaderObject {
public:
    virtual void unk0(int flags);
    virtual int unk4();
};

class D3DGraphicsDriver {
public:
    int unk0;
    void DestroyShader(D3DShaderObject* shader);
};
}

// FUNCTION: 0x00868D30
void D3DDriver::D3DGraphicsDriver::DestroyShader(D3DShaderObject* shader)
{
    int r = shader->unk4();
    if (r == 1)
        shader->unk0(1);
    else
        shader->unk0(1);
}
