namespace GraphicsStructures {
class ExportValue {
public:
    ExportValue(int* source);
    int row[4];
    float* target;          // +0x10
    int pad1;
    int unk18;
    int unk1C;
    wchar_t* name;          // +0x20
    int pad2;
    unsigned int valueType; // +0x28
    int pad3;
    void Init(int* source, wchar_t* name);
};
}

// FUNCTION: 0x00565ED0
void GraphicsStructures::ExportValue::Init(int* source, wchar_t* name)
{
    this->ExportValue::ExportValue(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    row[0] = source[0];
    row[1] = source[1];
    row[2] = source[2];
    row[3] = source[3];
}
