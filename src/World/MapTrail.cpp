#include "PCH/WorldPCH.h"
#include "MapTrail.h"
#include "Gff4/FieldIds.h"
#include "Gff4/StructReader.h"

// FUNCTION: 0x0080D410
MapTrailPoint::MapTrailPoint()
{
}

// FUNCTION: 0x0080D420
MapTrailPoint::~MapTrailPoint()
{
}

// FUNCTION: 0x0080D430 ECBase::ECDynArray<MapTrailPoint>::At

// FUNCTION: 0x0080D540
void MapTrailPoint::LoadFromResource(Gff4::StructReader *reader)
{
    unsigned int defaultX = 0;
    Gff4::Field *field = FindField(*reader, Gff4::FieldId::MapPointPosX);
    int positionX = reader->ReadDword(field, &defaultX);
    x = positionX;

    unsigned int defaultY = 0;
    field = FindField(*reader, Gff4::FieldId::MapPointPosY);
    int positionY = reader->ReadDword(field, &defaultY);
    y = positionY;
}

// FUNCTION: 0x0080D5D0
bool MapTrail::GetPoint(unsigned int index, MapTrailPoint *outPoint)
{
    bool ok = false;
    if (outPoint && index < points.size())
    {
        *outPoint = *points.At(index);
        ok = true;
    }
    return ok;
}

// FUNCTION: 0x0080D700
MapTrail::~MapTrail()
{
}

// FUNCTION: 0x0080DD50
MapTrail::MapTrail(const MapTrail &other)
    : primaryPinTag(other.primaryPinTag), secondPinTag(other.secondPinTag), points(other.points)
{
}

// FUNCTION: 0x0080DE40
MapTrail::MapTrail() : primaryPinTag(), secondPinTag(), points(0)
{
}

// FUNCTION: 0x0080DEB0
void MapTrail::LoadFromResource(Gff4::StructReader *reader)
{
    primaryPinTag = reader->ReadWStringById(Gff4::FieldId::MapTrailPin1Tag, ECBase::ECString());
    secondPinTag = reader->ReadWStringById(Gff4::FieldId::MapTrailPin2Tag, ECBase::ECString());

    Gff4::ListReader list;
    reader->ReadList(&list, reader->GetTemplateView().FindFieldById(Gff4::FieldId::MapPointList));
    for (unsigned int i = 0; i < Gff4::ListCount(list); ++i)
    {
        Gff4::StructReader element = list.GetStructElement(i);
        MapTrailPoint point;
        point.LoadFromResource(&element);
        points.push_back(point);
    }
}
