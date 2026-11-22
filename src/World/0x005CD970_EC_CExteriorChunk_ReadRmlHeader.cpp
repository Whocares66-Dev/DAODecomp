// Candidate for 0x005CD970 EC::CExteriorChunk::ReadRmlHeader.
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n);
    void push_back(const T& v);
private:
    int pad[4];
};
}

#include "Gff4/StructReader.h"

class IRoomLayout { public: void SetBounds(const void*, const void*); void ReadTreeInstances(void*); };

namespace EC {
class ChunkManager {
public:
    void* GetRoomBoundsMin(void* outVec3, int roomId);
    void* GetRoomBoundsMax(void* outVec3, int roomId);
};

class CExteriorChunk {
public:
    int pad0[5];
    int roomId;             // +0x14
    int pad1[2];            // +0x18
    Vec4 boundsMin;         // +0x20
    Vec4 boundsMax;         // +0x30
    Vec4 dynShadowDirection;// +0x40
    int pad2[(0x6c - 0x50) / 4];
    unsigned char dynShadowEnabled; // +0x6c
    int pad3[(0xc0 - 0x70) / 4];
    std::vector<unsigned int> lightVisList; // +0xc0
    int pad4[(0xf0 - 0xd0) / 4];
    Vec4 field_0xF0;        // +0xf0


    void ReadRmlHeader(void* reader, void* parent);
};
}

namespace Vector3 {
void* DivideScalar(void* out, void* v, float s);
namespace UnitZ {
extern int s_guard;
extern float s_vector[3];
}
}

namespace Math {
namespace Vector4f {
namespace UnitZW {
extern int s_guard;
extern Vec4 s_vector;
}
}
}

static __forceinline void AssignDir(Vec4& dst, const Vec4& src)
{
    if (&dst != &src) {
        int* d = (int*)&dst;
        const int* s = (const int*)&src;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
}

// FUNCTION: 0x005CD970
void EC::CExteriorChunk::ReadRmlHeader(void* reader, void* parent)
{
    Gff4::StructReader* r = (Gff4::StructReader*)reader;
    int scratch[7];
    Vec4 pos;
    Vec4 defA;
    defA.x = 0.0f;
    defA.y = 0.0f;
    defA.z = 0.0f;
    Vec4 tmp;
    r->ReadFloatVector3(&pos, r->GetTemplateView(&tmp)->FindFieldById(4), &defA.x);
    *(__m128*)&boundsMin = *(__m128*)&pos;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    tmp.w = 1.0f;
    Vec4* q = (Vec4*)r->ReadFloatVector4ById(&pos, 5, &tmp);
    boundsMax.x = q->x;
    boundsMax.y = q->y;
    boundsMax.z = q->z;
    boundsMax.w = q->w;
    if (parent != 0) {
        EC::ChunkManager* cm = (EC::ChunkManager*)parent;
        cm->GetRoomBoundsMin(&pos, roomId);
        cm->GetRoomBoundsMax(&defA, roomId);
        ((IRoomLayout*)this)->SetBounds(&pos, &defA);
        *(__m128*)&tmp = _mm_add_ps(_mm_load_ps(&pos.x), *(__m128*)&defA);
        Vec4* d = (Vec4*)Vector3::DivideScalar(&scratch[3], &tmp, 2.0f);
        *(__m128*)&field_0xF0 = *(__m128*)d;
    }
    unsigned char def = 1;
    void* fld0 = r->GetTemplateView(&scratch[3])->FindFieldById(0xbef);
    unsigned char flag = r->ReadByte(fld0, &def);
    dynShadowEnabled = (signed char)flag > 0;
    void* f = r->GetTemplateView(&scratch[3])->FindFieldById(0xc23);
    if (f != 0) {
        if ((Math::Vector4f::UnitZW::s_guard & 1) == 0) {
            Math::Vector4f::UnitZW::s_guard = Math::Vector4f::UnitZW::s_guard | 1;
            Math::Vector4f::UnitZW::s_vector.x = 0.0f;
            Math::Vector4f::UnitZW::s_vector.y = 0.0f;
            Math::Vector4f::UnitZW::s_vector.z = 1.0f;
            Math::Vector4f::UnitZW::s_vector.w = 0.0f;
        }
        defA.x = -Math::Vector4f::UnitZW::s_vector.x;
        defA.y = -Math::Vector4f::UnitZW::s_vector.y;
        defA.z = -Math::Vector4f::UnitZW::s_vector.z;
        defA.w = Math::Vector4f::UnitZW::s_vector.w;
        r->ReadFloatVector4(&tmp, r->GetTemplateView(&scratch[3])->FindFieldById(0xc23), &defA);
        AssignDir(dynShadowDirection, tmp);
    } else {
        r->GetTemplateView(&scratch[3])->FindFieldById(0xbee);
        if ((Vector3::UnitZ::s_guard & 1) == 0) {
            Vector3::UnitZ::s_guard = Vector3::UnitZ::s_guard | 1;
            Vector3::UnitZ::s_vector[0] = 0.0f;
            Vector3::UnitZ::s_vector[1] = 0.0f;
            Vector3::UnitZ::s_vector[2] = 1.0f;
        }
        defA.x = -Vector3::UnitZ::s_vector[0];
        defA.y = -Vector3::UnitZ::s_vector[1];
        defA.z = -Vector3::UnitZ::s_vector[2];
        r->ReadFloatVector3(&pos, r->GetTemplateView(&scratch[3])->FindFieldById(0xbee), &defA.x);
        tmp.x = pos.x;
        tmp.y = pos.y;
        tmp.z = pos.z;
        tmp.w = 0.0f;
        AssignDir(dynShadowDirection, tmp);
    }
    ((IRoomLayout*)this)->ReadTreeInstances(reader);
    lightVisList.resize(0);
    scratch[2] = -1;
    lightVisList.push_back((unsigned int&)scratch[2]);
}



