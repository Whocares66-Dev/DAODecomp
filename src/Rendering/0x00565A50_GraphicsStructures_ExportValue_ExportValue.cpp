namespace GraphicsStructures {
class ExportValue {
public:
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float w;                // +0x0c
    float* target;          // +0x10
    int pad1[5];
    unsigned int valueType; // +0x28
    int pad2;
    void Init(float* source);
};
}

// FUNCTION: 0x00565A50
void GraphicsStructures::ExportValue::Init(float* source)
{
    target = source;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
}
