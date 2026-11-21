#include "../../include/MapTrailPoint.h"

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
}

namespace Gff4 {
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    int ReadDword(void* field, unsigned int* out);
};
}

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
    void* field = reader->GetTemplateView(buf)->FindFieldById(0x5dd2);
    int v = reader->ReadDword(field, &local14);
    x = (float)v;

    unsigned int local28 = 0;
    field = reader->GetTemplateView(buf)->FindFieldById(0x5dd3);
    v = reader->ReadDword(field, &local28);
    y = (float)v;
}
