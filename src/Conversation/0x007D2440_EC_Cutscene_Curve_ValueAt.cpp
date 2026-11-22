#include "Gff4/TemplateView.h"
// Consolidated ListReader and StructReader headers conflict; compatible stand-ins follow.
namespace Gff4 {
class StructReader {
public:
    void* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    float ReadFloatById(unsigned int fieldId, float* defaultValue);
    void* ReadStructById(void* out, unsigned int id);
private:
    int pad[4];
};
class ListReader {
public:
    StructReader* GetStructElement(void* out, unsigned int index);
private:
    int pad[4];
};
}

namespace Bezier {
float __cdecl ValueAt(void* points, float t);
}

namespace EC {
namespace Cutscene {
struct __declspec(align(8)) BezierPts {
    float a, b, c, d, e, f, g, h;
};

class Curve {
public:
    float ValueAt(float time);
    int GetVertexCount();
    float GetVertexTime(unsigned int index);
    float GetVertexValue(unsigned int index);
private:
    float baseValue;                  // 0x00
    int* unk04;                       // 0x04
    int pad08[3];                     // 0x08
    Gff4::ListReader transitions;     // 0x14
    unsigned char flag24;             // 0x24
    float unk28;                      // 0x28
};
}
}

// FUNCTION: 0x007D2440
float EC::Cutscene::Curve::ValueAt(float time)
{
    unsigned char kind;
    struct { int third[4], second[4], first[4]; } buffers;
    Gff4::StructReader local58;
    Gff4::StructReader local48;
    BezierPts p;
    union { double lo; float value; } scalar;
    if (flag24 != 0) {
        return unk28;
    }
    if ((unk04 != 0 ? *unk04 : 0) == 0) {
        return baseValue;
    }
    {
        if ((scalar.lo = (double)time) <= GetVertexTime(0)) {
            return GetVertexValue(0);
        }
        int count = (unk04 != 0) ? *unk04 : 0;
        if ((scalar.lo = (double)time) >= GetVertexTime(count - 1)) {
            int last = (unk04 != 0) ? *unk04 : 0;
            return GetVertexValue(last - 1);
        }
        int index = 0;
        int i = 1;
        if (GetVertexCount() > 1) {
            scalar.lo = (double)time - 0.0001;
            do {
                float vt = GetVertexTime(i);
                if (scalar.lo < vt && vt < (double)time + 0.0001) {
                    return GetVertexValue(i);
                }
                if (time < vt) {
                    index = i - 1;
                    break;
                }
                ++i;
            } while (i < GetVertexCount());
        }
        kind = 0;
        Gff4::StructReader* s = transitions.GetStructElement(buffers.first, index);
        void* field = ((Gff4::TemplateView*)s->GetTemplateView(&local58))->FindFieldById(0x1504);
        unsigned char kind2 = s->ReadByte(field, &kind);
        switch (kind2) {
        case 0: {
            transitions.GetStructElement(buffers.second, index)->ReadStructById(&local48, 0x1505);
            transitions.GetStructElement(buffers.third, index)->ReadStructById(&local58, 0x1506);
            p.a = GetVertexTime(index);
            p.b = GetVertexValue(index);
            scalar.value = 0.0f;
            p.c = local48.ReadFloatById(0x14fa, &scalar.value);
            scalar.value = 0.0f;
            p.d = local48.ReadFloatById(0x14fb, &scalar.value);
            scalar.value = 0.0f;
            p.e = local58.ReadFloatById(0x14fa, &scalar.value);
            scalar.value = 0.0f;
            p.f = local58.ReadFloatById(0x14fb, &scalar.value);
            p.g = GetVertexTime(index + 1);
            p.h = GetVertexValue(index + 1);
            return Bezier::ValueAt(&p, time);
        }
        case 1: {
            float t0v = GetVertexTime(index);
            float v0 = GetVertexValue(index);
            scalar.value = GetVertexTime(index + 1);
            float v1 = GetVertexValue(index + 1);
            double delta = (double)v1 - v0;
            volatile float& fraction = scalar.value;
            fraction = (time - t0v) / (scalar.value - t0v);
            scalar.value = (float)(v0 + fraction * delta);
            return scalar.value;
        }
        case 2: {
            return GetVertexValue(index);
        }
        }
    }
    return baseValue;
}
