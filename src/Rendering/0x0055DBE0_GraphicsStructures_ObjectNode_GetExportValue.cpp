namespace Math {
class Vector4f {
public:
    float v[4];
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0xe0];
    Math::Vector4f localRotation;   // +0xE0
    char pad1[0x110 - 0xf0];
    Math::Vector4f localScale;      // +0x110
    char field120[0x10];            // +0x120
    char pad3[0x154 - 0x130];
    char* owner;                    // +0x154
    void* GetExportValue(int tag, unsigned char* outOwnerValue);
};
}

// FUNCTION: 0x0055DBE0
void* GraphicsStructures::ObjectNode::GetExportValue(int tag, unsigned char* outOwnerValue)
{
    void* result = 0;
    unsigned char flag = 0;
    switch (tag) {
    case 0:
        result = &this->localRotation;
        break;
    case 1:
        result = &this->field120[0];
        break;
    case 0x1b:
        result = &this->localScale;
        break;
    case 4:
        result = owner + 0x120;
        flag = 1;
        break;
    case 5:
        result = owner + 0x100;
        flag = 1;
        break;
    case 0x1a:
        result = owner + 0x5c;
        flag = 1;
        break;
    case 2:
        result = owner + 0x140;
        flag = 1;
        break;
    case 3:
        result = owner + 0x150;
        flag = 1;
        break;
    }
    if (outOwnerValue != 0) {
        *outOwnerValue = flag;
    }
    return result;
}
