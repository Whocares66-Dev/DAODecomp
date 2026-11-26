#include "Renderer/LightStatePool.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Math/Vector4f.h"
#include "Math/AABB.h"
#include <math.h>
#include <xmmintrin.h>
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/StreamDataXMLBuilder.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures {


class ObjectNodeMeshBlueprint {
public:
    void AttachToObject(void* owner, void* node);
};
}

namespace Math {
struct Vector4f;
}
namespace Gff4 {
struct Field {
    unsigned a;
    unsigned short type, b;
    unsigned offset;
};
struct TemplateView {
    int data[4];
    Field* FindFieldById(unsigned);
};

struct StructReader {
    ImageHeader* image;
    unsigned imageSize, typeIndex;
    char* dataPtr;
    unsigned* GetQword_0x0(unsigned*);
    TemplateView GetTemplateView();
    void* ReadStringPtr(void*, void*);
    unsigned ReadDword(unsigned*, unsigned*);
    StructReader GetStructField(Field*);
    Math::Vector4f ReadFloatVector4(void*, const Math::Vector4f&);
};
struct ListReader {
    char* data;
    ImageHeader* image;
    unsigned size, type;
    StructReader GetStructElement(unsigned);
};
} // namespace Gff4
namespace ECBase {

} // namespace ECBase
namespace Math {


struct __declspec(align(16)) Sphere {
    virtual ~Sphere() {}
    int pad[3];
    float centerX, centerY, centerZ, centerW, radius;
    Sphere();
    void SetCenterRadius(const void*);
};
} // namespace Math
namespace GraphicsStructures {
struct VertexElement {
    unsigned values[6];
    VertexElement();
};
struct MeshChunk {
    int unk0;
    ECBase::ECString name;
    VertexElement* elements;
    unsigned unk24, unk28, unk2c, unk30, unk34, unk38, unk3c, unk40, unk44, unk48, unk4c, unk50, unk54;
    void SetBounds(const void*, const void*);
};
bool __stdcall ReadMeshChunk(Gff4::StructReader reader, MeshChunk* chunk);
} // namespace GraphicsStructures

namespace Gff4 {
void* __cdecl CopyFloatVector4At(void*, void*, int);
Math::Vector4f StructReader::ReadFloatVector4(void* field, const Math::Vector4f& defaultValue) {
    Math::Vector4f out;
    if (field) {
        unsigned buf[2];
        unsigned* p = GetQword_0x0(buf);
        char* base = (char*)*p;
        char* data = base + *(int*)(base + 0x18);
        int offset = *(int*)((char*)field + 8) + (int)dataPtr - (int)data;
        CopyFloatVector4At(&out, data, offset);
    } else {
        out.x = defaultValue.x;
        out.y = defaultValue.y;
        out.z = defaultValue.z;
        out.w = defaultValue.w;
    }
    return out;
}
} // namespace Gff4

Math::Vector4f* Math::Vector4f::NormalizeW() {
    float s = (-fabsf(w) >= 0.0f) ? 1.0f : w;
    float r = 1.0f / s;
    __declspec(align(16)) float t[4];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    t[3] = r;
    __m128 b = _mm_load_ps(t);
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, b);
    _mm_store_ps(&x, v);
    return this;
}

namespace Gff4 {
unsigned ReadDwordAt(void*, unsigned);
unsigned StructReader::ReadDword(unsigned* field, unsigned* value) {
    if (field) {
        unsigned buf[2];
        StructReader* s = this;
        unsigned* q = s->GetQword_0x0(buf);
        int b = *(int*)(*(int*)q + 0x18) + *(int*)q;
        return ReadDwordAt((void*)b, field[2] + (unsigned)dataPtr - b);
    }
    return *value;
}
} // namespace Gff4

using namespace Gff4;
using namespace GraphicsStructures;
__forceinline unsigned ReadUInt(StructReader& r, unsigned id, const unsigned& def = 0) {
    Field* f = r.GetTemplateView().FindFieldById(id);
    return r.ReadDword((unsigned*)f, (unsigned*)&def);
}
__forceinline const wchar_t* ReadName(StructReader& r, unsigned id, const wchar_t* const& def = 0) {
    Field* f = r.GetTemplateView().FindFieldById(id);
    return (const wchar_t*)r.ReadStringPtr(f, (void*)&def);
}
// the point a homogeneous vector stands for (NormalizeW on a copy)
static __forceinline Math::Vector4f AsPoint(const Math::Vector4f& v) { Math::Vector4f p(v); p.NormalizeW(); return p; }
__forceinline Math::Vector4f ReadVector(StructReader& r, unsigned id, const Math::Vector4f& def) {
    return r.ReadFloatVector4(r.GetTemplateView().FindFieldById(id), def);
}

void* __cdecl memset(void* dst, int value, unsigned int count);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);


namespace GraphicsStructures {
class MeshBuilderXML2 {
public:
    int pad0[7];
    ECBase::ECDynArray<XMLBuilder*> unk1C;
    bool unk2C;
    int pad30[4];
    void CharacterData(const wchar_t* text, int length);
};
}

// From src/Rendering/0x0057CC30_GraphicsStructures_ObjectNodeMeshBlueprint_AttachToObject.cpp
// FUNCTION: 0x0057CC30
void GraphicsStructures::ObjectNodeMeshBlueprint::AttachToObject(void* owner, void* node)
{
    if (*(int*)((char*)owner + 0x30c) == 0) {
        void* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        Renderer::LightStatePool* pool = (Renderer::LightStatePool*)mgr;
        Renderer::LightState* r = pool->AcquireConstructed();
        *(Renderer::LightState**)((char*)node + 0x1bc) = r;
        return;
    }
    *(int*)((char*)node + 0x1bc) = *(int*)((char*)owner + 0x30c);
}

// From src/Rendering/0x0057E7D0_GraphicsStructures_ReadMeshChunk.cpp
// FUNCTION: 0x0057E7D0
bool __stdcall GraphicsStructures::ReadMeshChunk(Gff4::StructReader reader, MeshChunk* chunk) {

    chunk->name.Assign(ReadName(reader, 2));
    chunk->unk24 = ReadUInt(reader, 8000);
    chunk->unk28 = ReadUInt(reader, 8001);
    chunk->unk2c = ReadUInt(reader, 8002);
    chunk->unk30 = ReadUInt(reader, 8003);
    chunk->unk34 = ReadUInt(reader, 8004);
    chunk->unk40 = ReadUInt(reader, 8005);
    chunk->unk44 = ReadUInt(reader, 8006);
    chunk->unk48 = ReadUInt(reader, 8007);
    chunk->unk4c = ReadUInt(reader, 8008);
    chunk->unk50 = ReadUInt(reader, 8009);
    Field* field = reader.GetTemplateView().FindFieldById(8025);
    ListReader list;
    int listOffset;
    if (!field || (listOffset = *(int*)(reader.dataPtr + field->offset)) == -1) {
        list.data = 0;
        list.image = 0;
        list.size = 0;
        list.type = (unsigned)-1;
    } else {
        unsigned elementType = field->type;
        list.data = reader.image->dataBase + (char*)reader.image + listOffset;
        list.image = reader.image;
        list.size = reader.imageSize;
        list.type = elementType;
    }
    unsigned count = list.data ? *(unsigned*)list.data : 0;
    chunk->elements = new VertexElement[count + 1];
    unsigned i = 0;
    if (count > 0) {

        do {
            StructReader element = list.GetStructElement(i);
            chunk->elements[i].values[0] = ReadUInt(element, 8026);
            chunk->elements[i].values[1] = ReadUInt(element, 8027);
            chunk->elements[i].values[2] = ReadUInt(element, 8028);
            chunk->elements[i].values[3] = ReadUInt(element, 8029);
            chunk->elements[i].values[4] = ReadUInt(element, 8030);
            chunk->elements[i].values[5] = ReadUInt(element, 8031);
        } while (++i < count);
    }
    chunk->elements[count].values[0] = (unsigned)-1;
    StructReader bounds = reader.GetStructField(reader.GetTemplateView().FindFieldById(8020));
    Math::AABB box;
    Math::Sphere sphere;
    box.min.v = AsPoint(ReadVector(bounds, 8017, Math::Vector4f(0, 0, 0, 1))).v;
    box.max.v = AsPoint(ReadVector(bounds, 8018, Math::Vector4f(0, 0, 0, 1))).v;
    sphere.SetCenterRadius(&ReadVector(bounds, 8019, Math::Vector4f(0, 0, 0, 1)));
    chunk->SetBounds(&sphere, &box);
    unsigned value = ReadUInt(reader, 8034);
    if ((int)value > 0)
        chunk->unk54 = value;
    return true;
}

inline Math::CollisionObject::~CollisionObject() {}

// From src/Rendering/0x0057FE60_GraphicsStructures_MeshBuilderXML2_CharacterData.cpp
// FUNCTION: 0x0057FE60
void GraphicsStructures::MeshBuilderXML2::CharacterData(const wchar_t* text, int length)
{
    if (!unk2C) {
        if ((unk1C.Back())->unk4 == 4) {
            StreamDataXMLBuilder* b = static_cast<StreamDataXMLBuilder*>(unk1C.Back());
            int need = b->unk44 + length;
            if (b->unk48 <= (unsigned int)need + 1) {
                unsigned int cap = (unsigned int)need * 2 + 2;
                if (cap < 0x1000) {
                    cap = 0x1000;
                }
                wchar_t* dst = new wchar_t[cap];
                memset(dst, 0, cap * 2);
                b->unk48 = cap;
                if (b->unk40 != 0) {
                    memcpy(dst, b->unk40, b->unk44 * 2);
                    ::operator delete(b->unk40);
                }
                b->unk40 = dst;
            }
            memcpy(b->unk40 + b->unk44, text, length * 2);
            b->unk44 = b->unk44 + length;
            b->unk40[b->unk44] = 0;
        }
    }
}
