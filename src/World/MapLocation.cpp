#include "PCH/WorldPCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "MapLocation.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "Gff4/ZeroWordDefault.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "Gff4/RootedFile.h"
#include "Gff4/StructReader.h"
#include "Gff4/Template.h"

// File-scope constants in .rdata (0x00B24758..0x00B24767) immediately preceding MapLocationConnection's vftable.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kMapLocationFrameStep = 0.033333335f; // 0x00B24758
extern const float kMapLocationZero = 0.0f;              // 0x00B24764

// FUNCTION: 0x007F6860
MapLocationConnection::MapLocationConnection()
{
}

// FUNCTION: 0x007F6870
MapLocationConnection::MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost)
    : otherPinIndex(otherPin), trailIndex(route), cost(cost)
{
}

// FUNCTION: 0x007F6890
MapLocationConnection::MapLocationConnection(const MapLocationConnection &other)
    : otherPinIndex(other.otherPinIndex), trailIndex(other.trailIndex), cost(other.cost)
{
}

// FUNCTION: 0x007F68C0
MapLocationConnection::~MapLocationConnection()
{
}

// FUNCTION: 0x007F68D0 std::_Allocate<MapLocationConnection>

// FUNCTION: 0x007F6930 MapLocationConnection::`scalar deleting destructor'

// FUNCTION: 0x007F6950 ECBase::ECDynArray<MapLocationConnection>::At

// FUNCTION: 0x007F6990 std::_Copy_opt<MapLocationConnection*,MapLocationConnection*>

// FUNCTION: 0x007F69E0 std::_Uninit_copy<MapLocationConnection*,MapLocationConnection*,std::allocator<MapLocationConnection>>

// FUNCTION: 0x007F6A20 std::_Copy_backward_opt<MapLocationConnection*,MapLocationConnection*>

// FUNCTION: 0x007F6A80
void MapLocation::RegisterObject(int ownerMapId)
{
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), this));
    g_clientExoApp->GetModule()->SetNamedSlot(tag.GetValueAddress(), CGameObject_data.Get());
    this->ownerMapId = ownerMapId;
}

// FUNCTION: 0x007F6AF0 std::fill<MapLocationConnection*,MapLocationConnection>

// FUNCTION: 0x007F6B30 std::_Uninit_fill_n<MapLocationConnection*,unsigned int,MapLocationConnection>

// FUNCTION: 0x007F6B60
void MapLocation::SaveToStruct(Gff4::BlockRef *block)
{
    if (block->block)
    {
        CGameObject::SaveToStruct(block);
        if (block->HasField(Gff4::FieldId::SavegameWorldmapMapPinName))
            block->SetTlkString(Gff4::FieldId::SavegameWorldmapMapPinName, name.GetValueAddress());
        block->SetStringById(Gff4::FieldId::SavegameWorldmapMapPinTag, tag.GetValueAddress());
        block->SetInt8(Gff4::FieldId::SavegameWorldmapMapPinState, state.Get());
        if (block->HasField(Gff4::FieldId::SavegameWorldmapMapPinLastState))
            block->SetInt8(Gff4::FieldId::SavegameWorldmapMapPinLastState, lastState.Get());
        block->SetInt8(Gff4::FieldId::SavegameWorldmapMapPinRecentlyActivated, recentlyActivated.Get());
        if (block->HasField(Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously))
            block->SetInt8(Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously, activatedOnce);
    }
}

// FUNCTION: 0x007F6C60
bool MapLocation::GetConnection(unsigned int index, MapLocationConnection *out)
{
    bool result = false;
    if (out && index < connections.Count())
    {
        *out = *connections.At(index);
        result = true;
    }
    return result;
}

// FUNCTION: 0x007F6CB0 stdext::_Unchecked_move_backward<MapLocationConnection *,MapLocationConnection *>

// FUNCTION: 0x007F6CE0
void MapLocation::LoadFromResource(Gff4::StructReader *reader)
{
    unsigned char defaultState = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MapPinState);
    unsigned char initialState = reader->ReadByte(field, &defaultState);
    state.Set(initialState);

    lastState = state;

    unsigned int coordinate = 0;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MapPinPosX);
    coordinate = reader->ReadDword(field, &coordinate);
    int positionX = coordinate;
    x.Set(positionX);
    coordinate = 0;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MapPinPosY);
    coordinate = reader->ReadDword(field, &coordinate);
    int positionY = coordinate;
    y.Set(positionY);

    name.Set(reader->GetLocalisedString(Gff4::FieldId::MapPinName, LocString()));
    tooltip.Set(reader->GetLocalisedString(Gff4::FieldId::MapPinTooltip, LocString()));

    tag.Set(reader->ReadWStringById(Gff4::FieldId::MapPinTag, ECBase::ECString()));
    areaTag.Set(reader->ReadWStringById(Gff4::FieldId::MapPinAreatag, ECBase::ECString()));
    waypointOverride.Set(reader->ReadWStringById(Gff4::FieldId::MapPinWaypointOverride, ECBase::ECString()));

    // Both byte defaults reuse the low byte of the coordinate word.
    unsigned char *defaultByte = reinterpret_cast<unsigned char *>(&coordinate);
    *defaultByte = 0;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MapPinTerraintype);
    terrain = reader->ReadByte(field, defaultByte);
    *defaultByte = 0;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MapPinType);
    unsigned char locationType = reader->ReadByte(field, defaultByte);
    type.Set(locationType);
}

// FUNCTION: 0x007F7090
void MapLocation::LoadFromSave(Gff4::BlockRef *block)
{
    unsigned int defaultWord;
    if (block->block)
    {
        if (block->HasField(Gff4::FieldId::ObjectID))
        {
            defaultWord = 0;
            CGameObject_data.Set(block->GetRawDword(Gff4::FieldId::ObjectID, defaultWord));
        }
        if (block->HasField(Gff4::FieldId::SavegameWorldmapMapPinName))
        {
            defaultWord = 0;
            // GOG passes one zero word as the fallback. The HasField guard keeps GetTlkString on its field path.
            LocString loc = block->GetTlkString(Gff4::FieldId::SavegameWorldmapMapPinName,
                                                Gff4::ZeroWordDefault<LocString>(defaultWord));
            if (!loc.GetText()->empty())
                name.Set(loc);
        }
        if (block->HasField(Gff4::FieldId::SavegameWorldmapMapPinLastState))
        {
            defaultWord = 0;
            lastState.Set(
                static_cast<signed char>(block->GetUInt8(Gff4::FieldId::SavegameWorldmapMapPinLastState, defaultWord)));
        }
        defaultWord = 0;
        state.Set(static_cast<signed char>(block->GetUInt8(Gff4::FieldId::SavegameWorldmapMapPinState, defaultWord)));
        defaultWord = 0;
        recentlyActivated.Set(block->GetUInt8(Gff4::FieldId::SavegameWorldmapMapPinRecentlyActivated, defaultWord) ==
                              1);
        if (block->HasField(Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously))
        {
            defaultWord = 0;
            activatedOnce = block->GetUInt8(Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously, defaultWord) != 0;
        }
    }
}

// FUNCTION: 0x007F7260 std::vector<MapLocationConnection>::_Destroy

// FUNCTION: 0x007F7290 std::vector<MapLocationConnection>::_Tidy

// FUNCTION: 0x007F72E0 std::vector<MapLocationConnection>::_Ufill

// FUNCTION: 0x007F7320 std::vector<MapLocationConnection>::erase

// FUNCTION: 0x007F73A0 std::vector<MapLocationConnection>::_Umove<MapLocationConnection*>

// FUNCTION: 0x007F73D0 ECBase::ECDynArray<MapLocationConnection>::~ECDynArray

// FUNCTION: 0x007F73E0
MapLocation::~MapLocation()
{
    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(tag.GetValueAddress(), id);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    objects->RemoveObject(CGameObject_data.Get());
}

// FUNCTION: 0x007F7570 [thunk]:MapLocation::`vector deleting destructor'
// FUNCTION: 0x007F7580 [thunk]:MapLocation::`vector deleting destructor'
// FUNCTION: 0x007F7590 [thunk]:MapLocation::`vector deleting destructor'
// FUNCTION: 0x007F75A0 [thunk]:MapLocation::`vector deleting destructor'
// FUNCTION: 0x007F75B0 MapLocation::`scalar deleting destructor'

// FUNCTION: 0x007F75D0 std::vector<MapLocationConnection>::_Insert_n

// FUNCTION: 0x007F7870 std::vector<MapLocationConnection>::resize

// FUNCTION: 0x007F7950 std::vector<MapLocationConnection>::insert

// FUNCTION: 0x007F79E0 std::vector<MapLocationConnection>::push_back

// FUNCTION: 0x007F7A70 ECBase::ECDynArray<MapLocationConnection>::ECDynArray(unsigned int)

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
    AddField(t, Gff4::FieldId::SavegameWorldmapMapPinName, Gff4::kFieldTypeTlkString);
    AddField(t, Gff4::FieldId::SavegameWorldmapMapPinTag, Gff4::kFieldTypeString);
    AddField(t, Gff4::FieldId::SavegameWorldmapMapPinState, Gff4::kFieldTypeSint8);
    AddField(t, Gff4::FieldId::SavegameWorldmapMapPinLastState, Gff4::kFieldTypeSint8);
    AddField(t, Gff4::FieldId::SavegameWorldmapMapPinRecentlyActivated, Gff4::kFieldTypeSint8);
    AddField(t, Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously, Gff4::kFieldTypeSint8);
    return schemaBuilder->AddTemplate(&t);
}
} // namespace Gff4

// FUNCTION: 0x007F82C0
void MapLocation::AddConnection(int otherPin, int route, int cost)
{
    connections.push_back(MapLocationConnection(otherPin, route, cost));
}

// FUNCTION: 0x00AD35B0 `dynamic initializer for 'ECBase::ECDynArray<MapLocationConnection>::s_default''
// FUNCTION: 0x00AD8890 `dynamic atexit destructor for 'ECBase::ECDynArray<MapLocationConnection>::s_default''
