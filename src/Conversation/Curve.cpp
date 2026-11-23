#include "../../include/EC/Cutscene/Curve.h"
#include "Gff4/StructReader.h"

namespace Gff4 {
static __forceinline unsigned char ByteById(StructReader& reader, unsigned id, unsigned char& value) {
    TemplateView view;
    void* field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadByte(field, &value);
}
static __forceinline float FloatById(StructReader& reader, unsigned id, float value) {
    TemplateView view;
    void* field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadFloat(field, &value);
}
static __forceinline StructReader StructById(StructReader& reader, unsigned id) {
    TemplateView view;
    return reader.GetStructField((Field*)reader.GetTemplateView(&view)->FindFieldById(id));
}
}

namespace Bezier {
float __cdecl ValueAt(void* points, float t);
}

namespace EC {
namespace Cutscene {
struct __declspec(align(8)) BezierPts {
    float a, b, c, d, e, f, g, h;
};
}
}

namespace Bezier {
float __cdecl DerivativeAt(const float* pointsTimeValue4, float t);
}

namespace EC {
namespace Cutscene {
struct Pts {
    float a, b, c, d, e, f, g, h;
};
}
}

// From src/Conversation/0x007CF2D0_EC_Cutscene_Curve_GetVertexCount.cpp
// FUNCTION: 0x007CF2D0
int EC::Cutscene::Curve::GetVertexCount()
{
    if (vertices.elements != 0) {
        return *vertices.elements;
    }
    return 0;
}

// From src/Conversation/0x007D02C0_EC_Cutscene_Curve_GetVertexTime.cpp
// FUNCTION: 0x007D02C0
float EC::Cutscene::Curve::GetVertexTime(unsigned int index)
{
    float value = 0.0f;
    int buf1[4];
    int buf2[4];
    Gff4::StructReader* reader = vertices.GetStructElement(buf1, index);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf2))->FindFieldById(0x14fa);
    return reader->ReadFloat(field, &value);
}

// From src/Conversation/0x007D0310_EC_Cutscene_Curve_GetVertexValue.cpp
// FUNCTION: 0x007D0310
float EC::Cutscene::Curve::GetVertexValue(unsigned int index)
{
    float value = 0.0f;
    int buf1[4];
    int buf2[4];
    Gff4::StructReader* reader = vertices.GetStructElement(buf1, index);
    void* field = reader->GetTemplateView(buf2)->FindFieldById(0x14fb);
    return reader->ReadFloat(field, &value);
}

// From src/Conversation/0x007D2350_EC_Cutscene_Curve_Curve.cpp
// FUNCTION: 0x007D2350
EC::Cutscene::Curve::Curve(void* gff4Struct)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)gff4Struct;
    float def = 0.0f;
    int a[4];
    int b[4];
    void* f0 = ((Gff4::TemplateView*)reader->GetTemplateView(a))->FindFieldById(0x14e6);
    baseValue = reader->ReadFloat(f0, &def);
    reader->ReadList(a, ((Gff4::TemplateView*)reader->GetTemplateView(b))->FindFieldById(0x14e7));
    vertices = *(Gff4::ListReader*)a;
    reader->ReadList(a, ((Gff4::TemplateView*)reader->GetTemplateView(b))->FindFieldById(0x14e8));
    unk28 = 0.0f;
    unk24 = 0;
    transitions = *(Gff4::ListReader*)a;
}

// From src/Conversation/0x007D2440_EC_Cutscene_Curve_ValueAt.cpp
// FUNCTION: 0x007D2440
float EC::Cutscene::Curve::ValueAt(float time)
{
    unsigned char kind;
    struct { int third[4], second[4], first[4]; } buffers;
    Gff4::StructReader local58;
    Gff4::StructReader local48;
    BezierPts p;
    union { double lo; float value; } scalar;
    if (unk24 != 0) {
        return unk28;
    }
    if ((vertices.elements != 0 ? *vertices.elements : 0) == 0) {
        return baseValue;
    }
    {
        if ((scalar.lo = (double)time) <= GetVertexTime(0)) {
            return GetVertexValue(0);
        }
        int count = (vertices.elements != 0) ? *vertices.elements : 0;
        if ((scalar.lo = (double)time) >= GetVertexTime(count - 1)) {
            int last = (vertices.elements != 0) ? *vertices.elements : 0;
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

// From src/Conversation/0x007D2760_EC_Cutscene_Curve_SlopeAt.cpp
// FUNCTION: 0x007D2760
float EC::Cutscene::Curve::SlopeAt(float t)
{
    int count = (vertices.elements != 0) ? *vertices.elements : 0;
    if (count <= 1) return 0.0f;
    {
        if (t <= GetVertexTime(0)) {
            t = GetVertexTime(0);
        } else {
            if (!(t >= GetVertexTime(((vertices.elements != 0) ? *vertices.elements : 0) - 1))) {
                goto afterStore;
            }
            t = GetVertexTime(((vertices.elements != 0) ? *vertices.elements : 0) - 1);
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
            unsigned char k = Gff4::ByteById(*transitions.GetStructElement(kindBuffer, index), 0x1504, kindDefault);
            switch (k) {
            case 0: {
                Gff4::StructReader a = Gff4::StructById(transitions.GetStructElement(index), 0x1505);
                Gff4::StructReader b = Gff4::StructById(transitions.GetStructElement(index), 0x1506);
                Pts pts;
                pts.a = GetVertexTime(index);
                pts.b = GetVertexValue(index);
                pts.c = Gff4::FloatById(a, 0x14fa, 0.0f);
                pts.d = Gff4::FloatById(a, 0x14fb, 0.0f);
                pts.e = Gff4::FloatById(b, 0x14fa, 0.0f);
                pts.f = Gff4::FloatById(b, 0x14fb, 0.0f);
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

