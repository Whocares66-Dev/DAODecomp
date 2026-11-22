#pragma once

#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"

// The shared reader headers redefine one another and TemplateView. These
// declarations reconcile the reader APIs used by the matched Curve functions.
namespace Gff4 {
class StructReader {
public:
    unsigned int unk0, unk4, unk8, unkC;
    TemplateView* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    void* ReadList(void* out, void* field);
    float ReadFloatById(unsigned int fieldId, float* defaultValue);
    void* ReadStructById(void* out, unsigned int id);
    StructReader GetStructField(Field* field);
    __forceinline unsigned char ByteById(unsigned id, unsigned char& value) {
        TemplateView view;
        void* field = GetTemplateView(&view)->FindFieldById(id);
        return ReadByte(field, &value);
    }
    __forceinline float FloatById(unsigned id, float value) {
        TemplateView view;
        void* field = GetTemplateView(&view)->FindFieldById(id);
        return ReadFloat(field, &value);
    }
    __forceinline StructReader StructById(unsigned id) {
        TemplateView view;
        return GetStructField((Field*)GetTemplateView(&view)->FindFieldById(id));
    }
};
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
