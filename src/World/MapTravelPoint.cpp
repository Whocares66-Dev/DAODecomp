#include "MapTravelPoint.h"

#include "Gff4/BlockRef.h"
#include <string.h>

// FUNCTION: 0x007C56E0
MapTravelPoint::~MapTravelPoint()
{
}

// FUNCTION: 0x007C5790
void MapTravelPoint::WriteToSave(Gff4::BlockRef *writer)
{
    if (writer->block)
    {
        float value = x.Get();
        writer->SetFloat(0x419a, &value);
        value = y.Get();
        writer->SetFloat(0x419b, &value);
    }
}

// FUNCTION: 0x007C5A90
MapTravelPoint::MapTravelPoint() : x(0.0f), y(0.0f)
{
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
}

// FUNCTION: 0x007C5C10
MapTravelPoint::MapTravelPoint(float fx, float fy) : x(fx), y(fy)
{
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
}

// FUNCTION: 0x007C66E0
void MapTravelPoint::LoadFromSave(Gff4::BlockRef *reader)
{
    if (reader->block)
    {
        float defaultValue;
        memset(&defaultValue, 0, sizeof(defaultValue));
        x.Set(reader->GetFloat(0x419a, defaultValue));
        memset(&defaultValue, 0, sizeof(defaultValue));
        y.Set(reader->GetFloat(0x419b, defaultValue));
    }
}
