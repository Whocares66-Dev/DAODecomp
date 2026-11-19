// Candidate for 0x00A1FA50 Renderer::ScaleformRenderer::SetPixelShader.

namespace Renderer {

class ScaleformPixelShaderSink {
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24();
    virtual void SetPixelShaderSlot(int shader);
};

class ScaleformRenderer {
public:
    int pad0[0x38 / 4];
    ScaleformPixelShaderSink* sink;   // 0x38
    int pad1[(0x48 - 0x3C) / 4];
    int shaderTable[(0x104 - 0x48) / 4];  // 0x48, stride 28 bytes per index
    int currentPixelShader;               // 0x104

    void SetPixelShader(int index);
};

}

// FUNCTION: 0x00A1FA50
void Renderer::ScaleformRenderer::SetPixelShader(int index)
{
    if (index != currentPixelShader) {
        currentPixelShader = index;
        sink->SetPixelShaderSlot(shaderTable[index * 7]);
    }
}
