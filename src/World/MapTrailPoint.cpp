#include "../../include/MapTrailPoint.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// StructReader.h embeds a distinct, minimal TemplateView declaration.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

// From src/World/0x0080D410_MapTrailPoint_MapTrailPoint.cpp
// FUNCTION: 0x0080D410
MapTrailPoint::MapTrailPoint() {
}

// From src/World/0x0080D420_MapTrailPoint_MapTrailPoint.cpp
// FUNCTION: 0x0080D420
MapTrailPoint::~MapTrailPoint() {}

// From src/World/0x0080D540_MapTrailPoint_LoadFromResource.cpp
// FUNCTION: 0x0080D540
void MapTrailPoint::LoadFromResource(void* resourceStruct) {
    Gff4::StructReader* reader = (Gff4::StructReader*)resourceStruct;
    unsigned int local14 = 0;
    int buf[4];
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x5dd2);
    int v = reader->ReadDword((unsigned int*)field, &local14);
    x = (float)v;

    unsigned int local28 = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x5dd3);
    v = reader->ReadDword((unsigned int*)field, &local28);
    y = (float)v;
}
