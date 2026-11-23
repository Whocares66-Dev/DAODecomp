#pragma once
namespace Gff4 { class StructReader; }

#include "Gff4/Field.h"

namespace Gff4 {
class ListReader {
public:
    int* elements;
    unsigned int unk4, unk8, unkC;
    ListReader() : elements(0), unk4(0), unk8(0), unkC(0) {}
    StructReader GetStructElement(unsigned int index);
    StructReader* GetStructElement(void* out, unsigned int index);
};
}

namespace EC {
namespace Cutscene {
class Curve {
public:
    int GetVertexCount();
    float GetVertexTime(unsigned int index);
    float GetVertexValue(unsigned int index);
    Curve(void* gff4Struct);
    float ValueAt(float time);
    float SlopeAt(float t);
private:
    float baseValue;                 // 0x00
    Gff4::ListReader vertices;        // 0x04
    Gff4::ListReader transitions;     // 0x14
    unsigned char unk24;             // 0x24
    float unk28;                     // 0x28; sizeof(Curve) == 0x2C
};
}
}
