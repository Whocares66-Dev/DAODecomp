#include "../../include/MeleeRings.h"

extern "C" void _invalid_parameter_noinfo();



__forceinline float Distance(Vec4f* point, const Centre& position) {
    __declspec(align(16)) Vec4f p;
    p.x=position.x; p.y=position.y; p.z=position.z;
    __declspec(align(16)) Vec4f d;
    *(__m128*)&d = _mm_sub_ps(*(__m128*)point, *(__m128*)&p);
    float q = (d.x*d.x + d.y*d.y) + d.z*d.z;
    return sqrtf(q);
}

void __cdecl _invalid_parameter_noinfo();

void operator delete(void*) throw();

void* operator new(size_t);



void* operator_new(unsigned int size);

// From src/Game/0x007CBC50_MeleeRings_ClearBody.cpp
// FUNCTION: 0x007CBC50
void MeleeRings::ClearBody(unsigned int id)
{
    for (unsigned int i = 0; i < rings.size(); ++i) {
        Slot(i)->ClearBody(id);
    }
}

// From src/Game/0x007CBCA0_MeleeRings_BuildEdgeDistanceKeys.cpp
// FUNCTION: 0x007CBCA0
void MeleeRings::BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned,float> >* keys, Vec4f* point) {
    keys->Resize(rings._Size());
    unsigned count = keys->count;
    for (unsigned i=0; i<count; ++i) {
        (i>=count ? s_emptyEdgeKey : keys->data[i]).first=i;
        float dist=Distance(point,Slot(i)->centre);
        float radius=Slot(i)->radius;
        (i>=keys->count ? s_emptyEdgeKey : keys->data[i]).second=dist-radius;
        count=keys->count;
    }
}

// From src/Game/0x007CC060_MeleeRings_ReleaseClaim.cpp
// FUNCTION: 0x007CC060
void MeleeRings::ReleaseClaim(unsigned int id)
{
    for (unsigned int i = 0; i < rings.size(); ++i) {
        Slot(i)->ReleaseClaim(id);
    }
}

// From src/Game/0x007CC6E0_MeleeRings_GetBodiesInArc.cpp
// FUNCTION: 0x007CC6E0
void MeleeRings::GetBodiesInArc(void* out, float start, float end, unsigned ringIndex) { if (rings._Size() > ringIndex) Slot(ringIndex)->GetBodiesInArc((std::vector<unsigned int>*)out,start,end); }

// From src/Game/0x007CCAE0_MeleeRings_Clear.cpp
// FUNCTION: 0x007CCAE0
void MeleeRings::Clear(bool freeStorage) {
    unsigned int count = rings._Size();
    for (unsigned int i = 0; i < count; ++i) {
        MeleeRing* ring = rings[i];
        if (ring != 0) { ring->~MeleeRing(); operator delete(ring); }
    }
    if (freeStorage) {
        rings.clear();
        TemporaryRings().swap((TemporaryRings&)rings);
    } else {
        rings.resize(0, 0);
    }
}

// From src/Game/0x007CCC00_MeleeRings_MeleeRings.cpp
// FUNCTION: 0x007CCC00
MeleeRings::MeleeRings() : rings(0)
{
}

// From src/Game/0x007CCC10_MeleeRings_DestroyRings.cpp
// FUNCTION: 0x007CCC10
void MeleeRings::DestroyRings()
{
    Clear(true);
}

// From src/Game/0x007CCC30_MeleeRings_At.cpp
// FUNCTION: 0x007CCC30
MeleeRing* MeleeRings::At(unsigned int index)
{
    unsigned int count = rings._Size();
    if (index >= count) {
        int extra = (int)(index - count) + 1;
        rings.resize(extra + count);
    }
    for (unsigned int i = count; i < rings.size(); ++i) {
        Slot(i) = new MeleeRing();
    }
    return Slot(index);
}

// From src/Game/0x007CCD20_MeleeRings_MeleeRings.cpp
// FUNCTION: 0x007CCD20
MeleeRings::~MeleeRings()
{
    DestroyRings();
}



