namespace GraphicsStructures {
class ExportValue {
public:
    float value;            // +0x00
    int pad1[5];
    int unk18;
    int unk1C;
    wchar_t* name;          // +0x20
    void Init(float* source);
    void Init2(float* source, wchar_t* name);
};
}

// FUNCTION: 0x00565A00
void GraphicsStructures::ExportValue::Init2(float* source, wchar_t* name)
{
    Init(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    value = *source;
}
