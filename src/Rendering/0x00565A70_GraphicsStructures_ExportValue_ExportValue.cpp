// Candidate for 0x00565A70 GraphicsStructures::ExportValue::ExportValue.

namespace GraphicsStructures {
class ExportValue {
public:
    int x;                  // +0x00
    int y;                  // +0x04
    int z;                  // +0x08
    int w;                  // +0x0c
    int* target;            // +0x10
    int pad1[5];
    unsigned int valueType; // +0x28
    int pad2;
    void Init(int* source);
};
}

// FUNCTION: 0x00565A70
void GraphicsStructures::ExportValue::Init(int* source)
{
    target = source;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
}
