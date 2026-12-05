// The original translation unit of the object 0x0080D410..0x0080E010 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "MapTrail.h"
#include "Gff4/StructReader.h"

#include "MapTrailPoint.h"
#include "Gff4/TemplateView.h"

// FUNCTION: 0x0080D410
MapTrailPoint::MapTrailPoint()
{
}

// From src/World/0x0080D420_MapTrailPoint_MapTrailPoint.cpp
// FUNCTION: 0x0080D420
MapTrailPoint::~MapTrailPoint()
{
}

// From src/World/0x0080D540_MapTrailPoint_LoadFromResource.cpp
// FUNCTION: 0x0080D540
void MapTrailPoint::LoadFromResource(Gff4::StructReader *resourceStruct)
{
    Gff4::StructReader *reader = resourceStruct;
    unsigned int local14 = 0;
    Gff4::TemplateView buf;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x5dd2);
    int v = reader->ReadDword((unsigned int *)field, &local14);
    x = (float)v;

    unsigned int local28 = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x5dd3);
    v = reader->ReadDword((unsigned int *)field, &local28);
    y = (float)v;
}

#pragma inline_depth(0)

MapTrail &dao_emit_MapTrail_assign(MapTrail *dst, const MapTrail *src)
{
    return *dst = *src;
}

#pragma inline_depth()

// From src/World/0x0080D5D0_MapTrail_GetPoint.cpp
// FUNCTION: 0x0080D5D0
bool MapTrail::GetPoint(unsigned int index, void *outPoint)
{
    bool ok = false;
    if (outPoint != 0)
    {
        ECBase::ECDynArray<MapTrailPoint> *arr = &points;
        if (index < (unsigned int)arr->size())
        {
            MapTrailPoint *p = (MapTrailPoint *)arr->At(index);
            MapTrailPoint *out = (MapTrailPoint *)outPoint;
            out->x = p->x;
            out->y = p->y;
            ok = true;
        }
    }
    return ok;
}

// From src/World/0x0080D700_MapTrail_MapTrail.cpp
// FUNCTION: 0x0080D700
MapTrail::~MapTrail()
{
}

// From src/World/0x0080DD50_MapTrail_MapTrail_constMapTrail.cpp
// FUNCTION: 0x0080DD50
MapTrail::MapTrail(const MapTrail &other)
    : primaryPinTag(other.primaryPinTag), secondPinTag(other.secondPinTag), points(other.points)
{
}

// From src/World/0x0080DE40_MapTrail_MapTrail.cpp
// FUNCTION: 0x0080DE40
MapTrail::MapTrail() : primaryPinTag(), secondPinTag(), points(0)
{
}

// From src/World/0x0080DEB0_MapTrail_LoadFromResource.cpp
// FUNCTION: 0x0080DEB0
void MapTrail::LoadFromResource(Gff4::StructReader *resourceStruct)
{
    Gff4::StructReader *reader = resourceStruct;
    primaryPinTag = reader->ReadWStringById(0x5dcf, ECBase::ECString());
    secondPinTag = reader->ReadWStringById(0x5dd0, ECBase::ECString());

    Gff4::ListReader list = reader->ReadList(reader->GetTemplateView().FindFieldById(0x5dd1));
    for (unsigned int i = 0; i < (list.first ? *list.first : 0u); ++i)
    {
        Gff4::StructReader s = list.GetStructElement(i);
        MapTrailPoint p;
        p.LoadFromResource(&s);
        points.push_back(p);
    }
}
