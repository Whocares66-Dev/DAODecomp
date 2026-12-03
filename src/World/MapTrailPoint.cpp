// The original translation unit of the object 0x0080D410..0x0080D5D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "MapTrailPoint.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)

// From src/World/0x0080D410_MapTrailPoint_MapTrailPoint.cpp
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
