#include "PCH/WorldPCH.h"
#include "FilteredGroupedItemView.h"
#include "MapLocation.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "Gff4/RootedFile.h"
#include "Gff4/StructReader.h"
#include "Gff4/Template.h"

namespace
{
enum FieldTypeCode
{
    kFieldTypeSint8 = 1,
    kFieldTypeString = 14,
    kFieldTypeTlkString = 17
};
} // namespace

// File-scope constants in .rdata (0x00B24758..0x00B24767) immediately preceding MapLocationConnection's vftable.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kMapLocationFrameStep = 0.033333335f; // 0x00B24758
extern const float kMapLocationEpsilon = 0.000001f;      // 0x00B2475C
extern const float kMapLocationPi = 3.1415927f;          // 0x00B24760
extern const float kMapLocationZero = 0.0f;              // 0x00B24764

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

template __declspec(noinline) ECBase::ECDynArray<MapLocationConnection>::~ECDynArray();
template __declspec(noinline) MapLocationConnection &ECBase::ECDynArray<MapLocationConnection>::operator[](
    unsigned int);
template __declspec(noinline) void std::vector<MapLocationConnection>::push_back(const MapLocationConnection &);

// FUNCTION: 0x007F6860
MapLocationConnection::MapLocationConnection()
{
}

// FUNCTION: 0x007F6870
MapLocationConnection::MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost)
{
    otherPinIndex = otherPin;
    trailIndex = route;
    this->cost = cost;
}

// FUNCTION: 0x007F6890
MapLocationConnection::MapLocationConnection(const MapLocationConnection &other)
{
    otherPinIndex = other.otherPinIndex;
    trailIndex = other.trailIndex;
    cost = other.cost;
}

// FUNCTION: 0x007F68C0
MapLocationConnection::~MapLocationConnection()
{
}

// FUNCTION: 0x007F6A80
void MapLocation::RegisterObject(int ownerMapId)
{
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), reinterpret_cast<GameObject *>(this)));
    g_clientExoApp->GetModule()->SetNamedSlot(tag.GetValueAddress(), CGameObject_data.Get());
    this->ownerMapId = ownerMapId;
}

// FUNCTION: 0x007F6B60
void MapLocation::SaveToStruct(void *saveStruct)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(saveStruct);
    if (block->block)
    {
        CGameObject::SaveToStruct(block);
        if (block->HasField(0x419e))
            block->SetTlkString(0x419e, name.GetValueAddress());
        block->SetStringById(0x4193, tag.GetValueAddress());
        char value = static_cast<char>(state.Get());
        block->SetInt8(0x4194, &value);
        if (block->HasField(0x4199))
        {
            value = static_cast<char>(lastState.Get());
            block->SetInt8(0x4199, &value);
        }
        value = static_cast<char>(recentlyActivated.Get());
        block->SetInt8(0x4195, &value);
        if (block->HasField(0x4198))
        {
            value = static_cast<char>(activatedOnce);
            block->SetInt8(0x4198, &value);
        }
    }
}

// FUNCTION: 0x007F6C60
bool MapLocation::GetConnection(unsigned int index, void *outConnection)
{
    bool result = false;
    MapLocationConnection *out = static_cast<MapLocationConnection *>(outConnection);
    if (out && index < connections.Count())
    {
        *out = connections[index];
        result = true;
    }
    return result;
}

// StructReader declares the result buffer explicitly. In VC8 it is the first
// hidden argument of an ECString value return, so the temporary gets normal C++
// lifetime.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringValue)(unsigned int, const ECBase::ECString &);

// FUNCTION: 0x007F6CE0
void MapLocation::LoadFromResource(void *resourceStruct)
{
    Gff4::StructReader *reader = static_cast<Gff4::StructReader *>(resourceStruct);

    unsigned char byte = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(0x5dc3);
    unsigned char initialState = reader->ReadByte(field, &byte);
    state.Set(initialState);

    SmartData::Attribute<int> *current = &state;
    const SmartData::InternalStorage<int> *storage = current;
    lastState.value = storage->value;
    const SmartData::ObserverNotification *notification = current;
    lastState.observers = notification->observers;

    unsigned int value = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dc4);
    value = reader->ReadDword(field, &value);
    x.Set(static_cast<float>(static_cast<int>(value)));
    value = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dc5);
    value = reader->ReadDword(field, &value);
    y.Set(static_cast<float>(static_cast<int>(value)));

    name.Set(reader->GetLocalisedString(0x5dc6, LocString()));
    tooltip.Set(reader->GetLocalisedString(0x5dd4, LocString()));

    const ReadStringValue readString = reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById);
    tag.Set((reader->*readString)(0x5dc7, ECBase::ECString()));
    areaTag.Set((reader->*readString)(0x5dc8, ECBase::ECString()));
    waypointOverride.Set((reader->*readString)(0x5dcd, ECBase::ECString()));

    unsigned char *defaultByte = reinterpret_cast<unsigned char *>(&value);
    *defaultByte = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dc9);
    terrain = reader->ReadByte(field, defaultByte);
    *defaultByte = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dca);
    unsigned char locationType = reader->ReadByte(field, defaultByte);
    type.Set(locationType);
}

// FUNCTION: 0x007F7090
void MapLocation::LoadFromSave(void *saveStruct)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(saveStruct);
    unsigned int value;
    if (block->block)
    {
        if (block->HasField(0x17))
        {
            value = 0;
            CGameObject_data.Set(block->GetRawDword(0x17, &value));
        }
        if (block->HasField(0x419e))
        {
            value = 0;
            LocString loc = block->GetTlkString(0x419e, *reinterpret_cast<const LocString *>(&value));
            if (!loc.GetText()->empty())
                name.Set(loc);
        }
        if (block->HasField(0x4199))
        {
            value = 0;
            lastState.Set(static_cast<signed char>(block->GetUInt8(0x4199, reinterpret_cast<unsigned char *>(&value))));
        }
        value = 0;
        state.Set(static_cast<signed char>(block->GetUInt8(0x4194, reinterpret_cast<unsigned char *>(&value))));
        value = 0;
        recentlyActivated.Set(block->GetUInt8(0x4195, reinterpret_cast<unsigned char *>(&value)) == 1);
        if (block->HasField(0x4198))
        {
            value = 0;
            activatedOnce = block->GetUInt8(0x4198, reinterpret_cast<unsigned char *>(&value)) != 0;
        }
    }
}

// FUNCTION: 0x007F73E0
MapLocation::~MapLocation()
{
    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(tag.GetValueAddress(), id);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    objects->RemoveObject(CGameObject_data.Get());
}

// FUNCTION: 0x007F7AE0
MapLocation::MapLocation(unsigned int owner)
    : CGameObject(0x11, -1), ownerMapId(owner), type(0), terrain(0), state(0), lastState(0), x(0.0f), y(0.0f),
      name(LocString()), tooltip(LocString()), tag(ECBase::ECString()), areaTag(ECBase::ECString()),
      waypointOverride(ECBase::ECString()), recentlyActivated(false), activatedOnce(0), connections(0)
{
    AddNamedMember(L"Type", &type);
    AddNamedMember(L"State", &state);
    AddNamedMember(L"LastState", &lastState);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Tooltip", &tooltip);
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
    AddNamedMember(L"Tag", &tag);
    AddNamedMember(L"AreaTag", &areaTag);
    AddNamedMember(L"WaypointOverride", &waypointOverride);
    AddNamedMember(L"RecentlyActivated", &recentlyActivated);
}

namespace Gff4
{
// FUNCTION: 0x007F81A0
unsigned int __cdecl DefineMapLocationStruct(RootedFile *schemaBuilder)
{
    Template t(0x4c50414d);
    CGameObject::DefineObjectIdField(&t, schemaBuilder);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinName, kFieldTypeTlkString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinTag, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinState, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinLastState, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinRecentlyActivated, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously, kFieldTypeSint8);
    return schemaBuilder->AddTemplate(&t);
}
} // namespace Gff4

// FUNCTION: 0x007F82C0
void MapLocation::AddConnection(int a, int b, int c)
{
    connections.push_back(MapLocationConnection(a, b, c));
}

// FUNCTION: 0x007F8370 std::vector<FilteredGroupedItemView::Entry>::size
template std::vector<FilteredGroupedItemView::Entry>::size_type std::vector<FilteredGroupedItemView::Entry>::size()
    const;

// FUNCTION: 0x007F6950 ECBase::ECDynArray<MapLocationConnection>::operator[]
