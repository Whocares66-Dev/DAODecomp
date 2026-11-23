#include "../../include/MapTrail.h"
#include "Gff4/StructReader.h"

// VC8 passes the result string in the first, hidden stack argument.
typedef std::wstring (Gff4::StructReader::*ReadStringValue)(unsigned int, const std::wstring&);

MapTrailPoint::MapTrailPoint() {}

// From src/World/0x007C7070_MapTrail_operator.cpp
// FUNCTION: 0x007C7070
void* MapTrail::operator=(void* other)
{
    MapTrail* o = (MapTrail*)other;
    primaryPinTag = o->primaryPinTag;
    secondPinTag = o->secondPinTag;
    points = o->points;
    return this;
}

// From src/World/0x0080D5D0_MapTrail_GetPoint.cpp
// FUNCTION: 0x0080D5D0
bool MapTrail::GetPoint(unsigned int index, void* outPoint)
{
    bool ok = false;
    if (outPoint != 0) {
        ECBase::ECDynArray<MapTrailPoint>* arr = &points;
        if (index < (unsigned int)arr->size()) {
            MapTrailPoint* p = (*arr)[index];
            MapTrailPoint* out = (MapTrailPoint*)outPoint;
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
MapTrail::MapTrail(const MapTrail& other)
    : primaryPinTag(other.primaryPinTag),
      secondPinTag(other.secondPinTag),
      points(other.points)
{
}

// From src/World/0x0080DE40_MapTrail_MapTrail.cpp
// FUNCTION: 0x0080DE40
MapTrail::MapTrail()
    : primaryPinTag(), secondPinTag(), points(0)
{
}

// From src/World/0x0080DEB0_MapTrail_LoadFromResource.cpp
// FUNCTION: 0x0080DEB0
void MapTrail::LoadFromResource(Gff4::StructReader* resourceStruct)
{
    Gff4::StructReader* reader = resourceStruct;
    primaryPinTag = (reader->*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(0x5dcf, std::wstring());
    secondPinTag = (reader->*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(0x5dd0, std::wstring());

    Gff4::ListReader list = reader->ReadList(reader->GetTemplateView().FindFieldById(0x5dd1));
    for (unsigned int i = 0; i < list.size(); ++i) {
        Gff4::StructReader s = list.GetStructElement(i);
        MapTrailPoint p;
        p.LoadFromResource(&s);
        points.push_back(p);
    }
}

