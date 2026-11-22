#include "Gff4/TemplateView.h"
// The consolidated Gff4 headers conflict; retain compatible declarations here.
namespace Gff4 {
struct Field;
class StructReader {
public:
    unsigned int unk0, unk4, unk8, unkC;
    TemplateView* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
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
    unsigned int unk0, unk4, unk8, unkC;
    StructReader GetStructElement(unsigned int index);
    StructReader* GetStructElement(void* out, unsigned int index);
};
}

namespace Bezier {
float __cdecl DerivativeAt(const float* pointsTimeValue4, float t);
}

namespace EC {
namespace Cutscene {
class Curve {
public:
    float GetVertexTime(unsigned int index);
    float GetVertexValue(unsigned int index);
    int GetVertexCount();
    float SlopeAt(float t);
private:
    int pad0;                     // 0x00
    int* unk04;                   // 0x04
    int pad08[3];                 // 0x08
    Gff4::ListReader transitions; // 0x14
};

struct Pts {
    float a, b, c, d, e, f, g, h;
};
}
}

// FUNCTION: 0x007D2760
float EC::Cutscene::Curve::SlopeAt(float t)
{
    int count = (unk04 != 0) ? *unk04 : 0;
    if (count <= 1) return 0.0f;
    {
        if (t <= GetVertexTime(0)) {
            t = GetVertexTime(0);
        } else {
            if (!(t >= GetVertexTime(((unk04 != 0) ? *unk04 : 0) - 1))) {
                goto afterStore;
            }
            t = GetVertexTime(((unk04 != 0) ? *unk04 : 0) - 1);
        }
afterStore:
        unsigned int index = 0;
        unsigned int i = 1;
        if (GetVertexCount() > 1) {
            do {
                float v = GetVertexTime(i);
                if (v >= t) {
                    index = i - 1;
                    break;
                }
                i++;
            } while ((int)i < GetVertexCount());
        }
        unsigned int next = index + 1;
        double d = GetVertexTime(next);
        float seg = (float)(d - GetVertexTime(index));
        if (seg <= 1e-06f) return 0.0f;
        {
            int kindBuffer[4];
            unsigned char kindDefault = 0;
            unsigned char k = transitions.GetStructElement(kindBuffer, index)->ByteById(0x1504, kindDefault);
            switch (k) {
            case 0: {
                Gff4::StructReader a = transitions.GetStructElement(index).StructById(0x1505);
                Gff4::StructReader b = transitions.GetStructElement(index).StructById(0x1506);
                Pts pts;
                pts.a = GetVertexTime(index);
                pts.b = GetVertexValue(index);
                pts.c = a.FloatById(0x14fa, 0.0f);
                pts.d = a.FloatById(0x14fb, 0.0f);
                pts.e = b.FloatById(0x14fa, 0.0f);
                pts.f = b.FloatById(0x14fb, 0.0f);
                pts.g = GetVertexTime(next);
                pts.h = GetVertexValue(next);
                return Bezier::DerivativeAt(&pts.a, t) / seg;
            }
            case 1: {
                float v1 = GetVertexValue(index);
                float v2 = GetVertexValue(next);
                return (v2 - v1) / seg;
            }
            default: return 0.0f;
            }
        }
    }
    return 0.0f;
}
