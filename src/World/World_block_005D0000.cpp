#include "Gff4/StructReader.h"
#include "AtmosphereConstants.h"
#include <math.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};
class AtmosphereSky {
    public: float v[0x180/4];
    void SetDefaults(int);
};
namespace EC {
    class ChunkManager {
        public: char pad0[0x120];
        AtmosphereSky liveAtmosphere;
        AtmosphereConstants areaAtmosphere;
        void ReadAtmosphere(Gff4::StructReader*);
    };
}
__forceinline void* operator new(unsigned int, void* p) {
    return p;
}
// Reuse aligned storage across the reader, vector, and fallback-color phases.
struct AtmosphereReadWorkspace {
    union {
        unsigned int readerStorage[sizeof(Gff4::StructReader)/sizeof(unsigned int)];
        Vec4 defaultColor;
    };
    Vec4 a;
    Vec4 b;
    int view[4];
};

class CRoom {
public:
    virtual ~CRoom() {}
    void SetModelHandle(unsigned int index, void* value);
    int pad0[0x324 / 4 - 1];   // +0x04 .. +0x323 (vftable pointer at +0 is implicit)
    void** modelHandles;       // +0x324
};

class IRoomLayout {
public:
    char pad0[0x268];
    int unk268;
    int GetState();
};

namespace Math {
struct Vector3f {
    float x;
    float y;
    float z;
    __forceinline Vector3f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace EC {
class RoomDecider {
public:
    virtual void unk0();
    virtual void Decide(void* layout, void* chunkViewer, void* room, void* outState);
};

class ChunkViewer {
public:
    ChunkViewer(unsigned int id);
    void DecideRoomState(void* layout, void* room, void* outState);
    RoomDecider* decider;
    int pad4[3];
    Math::Vector3f position;
    int pad1C;
    bool active;
};
}

// From src/World/0x005D00B0_EC_ChunkManager_ReadAtmosphere.cpp
// FUNCTION: 0x005D00B0
void EC::ChunkManager::ReadAtmosphere(Gff4::StructReader* gff) {
    liveAtmosphere.SetDefaults(0);
    AtmosphereReadWorkspace work;
    bool needsFallbackColor = true;
    Gff4::Field* field;
    field = gff->GetTemplateView(&work.b)->FindFieldById(0x57e4);
    float zero;
    if (field) {
        new (work.readerStorage) Gff4::StructReader(gff->GetStructField(field));
        Gff4::StructReader& reader = *reinterpret_cast<Gff4::StructReader*>(work.readerStorage);
        zero = 0.0f;
        liveAtmosphere.v[0x34/4] = (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57f8), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x38/4] = (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57f9), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x3c/4] = (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fa), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x40/4] = (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fb), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x44/4] = (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fc), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x48/4] = (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fe), reader.ReadFloat(field, &zero));
        Vec4& a=work.a;
        Vec4& b=work.b;
        if (reader.GetTemplateView(&work.b)->FindFieldById(0x57f7)) {
            a.x=0;
            a.y=0;
            a.z=0;
            reader.ReadFloatVector3(&b, reader.GetTemplateView(work.view)->FindFieldById(0x57f7), &a.x);
            liveAtmosphere.v[0x28/4]=b.x;
            liveAtmosphere.v[0x2c/4]=b.y;
            liveAtmosphere.v[0x30/4]=b.z;
            needsFallbackColor = false;
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5800)) {
            zero=0;
            liveAtmosphere.v[0x4c/4]=(field = reader.GetTemplateView(work.view)->FindFieldById(0x5800), reader.ReadFloat(field, &zero));
        }
        else liveAtmosphere.v[0x4c/4]=1.0f;
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5801)) {
            Vec4& a=work.b;
            Vec4& b=work.a;
            a.x=0;
            a.y=0;
            a.z=0;
            reader.ReadFloatVector3(&b,reader.GetTemplateView(work.view)->FindFieldById(0x5801),&a.x);
            liveAtmosphere.v[0]=b.x;
            liveAtmosphere.v[1]=b.y;
            liveAtmosphere.v[2]=b.z;
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5802)) {
            zero = 0.0f;
            liveAtmosphere.v[0xc/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x5802), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5803)) {
            zero = 0.0f;
            liveAtmosphere.v[0x10/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x5803), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5805)) {
            zero=0;
            liveAtmosphere.v[0x1c/4]=(field = reader.GetTemplateView(work.view)->FindFieldById(0x5805), reader.ReadFloat(field, &zero));
        }
        else liveAtmosphere.v[0x1c/4]=liveAtmosphere.v[0xc/4];
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5806)) {
            zero=0;
            liveAtmosphere.v[0x20/4]=(field = reader.GetTemplateView(work.view)->FindFieldById(0x5806), reader.ReadFloat(field, &zero));
        }
        else liveAtmosphere.v[0x20/4]=liveAtmosphere.v[0x10/4];
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5807)) {
            zero = 0.0f;
            liveAtmosphere.v[0x24/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x5807), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5804)) {
            zero = 0.0f;
            liveAtmosphere.v[0x14/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x5804), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58ac)) {
            zero = 0.0f;
            liveAtmosphere.v[0x74/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x58ac), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58ad)) {
            zero = 0.0f;
            liveAtmosphere.v[0x78/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x58ad), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58ae)) {
            zero = 0.0f;
            liveAtmosphere.v[0x80/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x58ae), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58af)) {
            zero = 0.0f;
            liveAtmosphere.v[0x7c/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x58af), reader.ReadFloat(field, &zero));
        }
    }
    if (needsFallbackColor) {
        Vec4& color=work.b;
        Vec4& def=work.defaultColor;
        def.x=0;
        def.y=0;
        def.z=0;
        def.w=0;
        gff->ReadVector4ById(&color,0xc50,&def);
        zero = (float)fabs(color.x)*0.29899999499320984 + (float)fabs(color.y)*0.5870000123977661 + (float)fabs(color.z)*0.11400000005960464;
        if (zero > 0.10000000149011612) {
            liveAtmosphere.v[0x28/4]=color.x;
            liveAtmosphere.v[0x2c/4]=color.y;
            liveAtmosphere.v[0x30/4]=color.z;
        }
        else {
            liveAtmosphere.v[0x28/4]=1.0f;
            liveAtmosphere.v[0x2c/4]=1.0f;
            liveAtmosphere.v[0x30/4]=1.0f;
        }
    }
    field=gff->GetTemplateView(work.view)->FindFieldById(0x5848);
    if (field) {
        Vec4& a=work.b;
        Vec4& b=work.a;
        new (work.readerStorage) Gff4::StructReader(gff->GetStructField(field));
        Gff4::StructReader& reader = *reinterpret_cast<Gff4::StructReader*>(work.readerStorage);
        zero = 0.0f;
        liveAtmosphere.v[0x54/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x585c), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x58/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x585d), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x5c/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x585e), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x60/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x585f), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.v[0x64/4] = (field = reader.GetTemplateView(work.view)->FindFieldById(0x5860), reader.ReadFloat(field, &zero));
        a.x=0;
        a.y=0;
        a.z=0;
        reader.ReadFloatVector3(&b,reader.GetTemplateView(work.view)->FindFieldById(0x5861),&a.x);
        liveAtmosphere.v[0x68/4]=b.x;
        liveAtmosphere.v[0x6c/4]=b.y;
        liveAtmosphere.v[0x70/4]=b.z;
    }
    *(int*)&liveAtmosphere.v[0x84/4]=1;
    areaAtmosphere.operator=(&liveAtmosphere);
}

// From src/World/0x005D1FA0_CRoom_SetModelHandle.cpp
// FUNCTION: 0x005D1FA0
void CRoom::SetModelHandle(unsigned int index, void* value)
{
    modelHandles[index] = value;
}

// From src/World/0x005D33B0_IRoomLayout_GetState.cpp
// FUNCTION: 0x005D33B0
int IRoomLayout::GetState()
{
    return unk268;
}

// From src/World/0x005D3EB0_EC_ChunkViewer_DecideRoomState.cpp
// FUNCTION: 0x005D3EB0
void EC::ChunkViewer::DecideRoomState(void* layout, void* room, void* outState)
{
    RoomDecider* d = decider;
    if (d == 0) {
        d = *(RoomDecider**)((char*)layout + 0x4e4);
    }
    if (room != 0 && d != 0 && active) {
        d->Decide(layout, this, room, outState);
        return;
    }
    *(int*)outState = 0;
}
