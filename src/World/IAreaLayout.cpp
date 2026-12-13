// The original translation unit of the object 0x005CF920..0x005D1FA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "IAreaLayout.h"
#include "EC/ChunkManager.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/VectorUA4f.h"
#include "FixedArray.h"
#include "AtmosphereSky.h"
#include <math.h>
#include "Resources.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include "EC/RoomBounds.h"
#include <new>
#include "EC/RoomBoundsMap.h"

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x005CF920
ECBase::ECString *EC::ChunkManager::GetTreeController(int index)
{
    if (index <= i84 && arr80 != 0)
    {
        return arr80 + index;
    }
    return &g_emptyString;
}

// FUNCTION: 0x005CF950
void __thiscall EC::ChunkManager::SetChunkSize(float width, float height)
{
    static float s_minChunkExtent = 32.0f;
    fa8 = width;
    fac = height;
    float extent = height < width ? width : height;
    fb0 = (extent > s_minChunkExtent ? extent : s_minChunkExtent) * 1.41f;
}

// Slot 5: the exe shares this body with the other `return 0` functions (0x004137B0).
IRoomLayout *IAreaLayout::GetLayoutChunk()
{
    return 0;
}

// FUNCTION: 0x005CF9B0 std::_Copy_opt<Math::CollisionOutputParameter *, Math::CollisionOutputParameter *, std::forward_iterator_tag>

// FUNCTION: 0x005CFA40
void IAreaLayout::Clear()
{
    if (rooms.Size() > 0)
        rooms.DeleteAll();
    if (arr80)
    {
        delete[] arr80;
        arr80 = 0;
    }
    if (lightSubsets)
    {
        ::operator delete(lightSubsets);
        lightSubsets = 0;
        lightSubsetCount = 0;
    }
}

// FUNCTION: 0x005CFAC0
IRoomLayout *IAreaLayout::GetRoomAtIndex(int index)
{
    IRoomLayout *room = 0;
    if (index < static_cast<int>(rooms.Size()))
        room = rooms[index];
    return room;
}

// FUNCTION: 0x005CFAF0
IRoomLayout *IAreaLayout::GetRoomById(int id)
{
    for (unsigned int i = 0; i < rooms.Size(); ++i)
    {
        if (rooms[i] && rooms[i]->roomId == id)
            return rooms[i];
    }
    return 0;
}

// FUNCTION: 0x005CFB70
void EC::ChunkManager::SetAtmosphere(AtmosphereSky *src)
{
    liveAtmosphere = *src;
    liveAtmosphere.dirty = 1;
    liveAtmosphere.Recompute(this, 0.0f, 1.0003f, 2.545e25f, 0.0035f);
}

// FUNCTION: 0x005CFBD0
void EC::ChunkManager::ResetAtmosphere()
{
    SetAtmosphere(&areaAtmosphere);
}

// FUNCTION: 0x005CFBE0 std::_Tree<std::_Tmap_traits<int, EC::RoomBounds>>::const_iterator::_Dec

// RoomAt uses the same inlined lookup and default at 0x00BF9CB0.
// FUNCTION: 0x005CFC70 ECBase::ECDynArray<Math::CollisionOutputParameter>::At
template Math::CollisionOutputParameter *ECBase::ECDynArray<Math::CollisionOutputParameter>::At(unsigned int);

// FUNCTION: 0x005CFCB0
EC::RoomBounds::RoomBounds(const float *min, const float *max, const wchar_t *n)
    : minX(min[0]), minY(min[1]), minZ(min[2]), maxX(max[0]), maxY(max[1]), maxZ(max[2]), name(n)
{
}

// FUNCTION: 0x005CFCF0 std::vector<Math::CollisionOutputParameter>::size

// FUNCTION: 0x005CFD10 stdext::unchecked_copy<Math::CollisionOutputParameter *, Math::CollisionOutputParameter *>

// FUNCTION: 0x005CFD60
void EC::ChunkManager::ReadGlobalWindName(Gff4::StructReader *gff)
{
    s2c = gff->ReadWStringById(Gff4::FieldId::EnvAreaGlobalwindResRef, ECBase::ECString());
}

// FUNCTION: 0x005CFDF0 std::_Tree<std::_Tmap_traits<int, EC::RoomBounds>>::find
// FUNCTION: 0x005CFE60 std::_Tree_nod<std::_Tmap_traits<int, EC::RoomBounds>>::_Node::_Node

// FUNCTION: 0x005CFED0
void EC::ChunkManager::ReadTreeControllers(Gff4::StructReader *reader)
{
    Gff4::ListReader list;
    reader->ReadList(&list, reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvAreaTreecontrollerList));
    unsigned int count = Gff4::ListCount(list);
    if (count)
    {
        i84 = count;
        arr80 = new ECBase::ECString[count];
        int i = 0;
        if (i < i84)
        {
            const wchar_t *empty = 0;
            do
            {
                Gff4::StructReader element = list.GetStructElement(i);
                Gff4::Field *field = element.GetTemplateView().FindFieldById(Gff4::FieldId::EnvTreeFile);
                const wchar_t *name = element.ReadStringPtr(field, &empty);
                arr80[i].Assign(name);
                ++i;
            } while (i < i84);
        }
    }
    if (reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvTreeColorLevelTint) != 0)
    {
        Math::Vector4f defaults(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f out;
        reader->ReadFloatVector4(&out, reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvTreeColorLevelTint),
                                 &defaults.x);
        v90 = out;
    }
}

static inline float ReadFloatField(Gff4::StructReader &reader, unsigned int id)
{
    float value = 0.0f;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, &value);
}

// FUNCTION: 0x005D00B0
void EC::ChunkManager::ReadAtmosphere(Gff4::StructReader *gff)
{
    liveAtmosphere.SetDefaults(0);
    bool needsFallbackColor = true;
    Gff4::Field *field = gff->GetTemplateView().FindFieldById(Gff4::FieldId::AtmoData);
    if (field)
    {
        Gff4::StructReader reader = gff->GetStructField(field);
        liveAtmosphere.sunIntensity = ReadFloatField(reader, Gff4::FieldId::AtmoSunIntensity);
        liveAtmosphere.turbidity = ReadFloatField(reader, Gff4::FieldId::AtmoTurbidity);
        liveAtmosphere.earthReflectance = ReadFloatField(reader, Gff4::FieldId::AtmoEarthReflectance);
        liveAtmosphere.mieMultiplier = ReadFloatField(reader, Gff4::FieldId::AtmoMieMultiplier);
        liveAtmosphere.rayleighMultiplier = ReadFloatField(reader, Gff4::FieldId::AtmoRayleighMultiplier);
        liveAtmosphere.distanceMultiplier = ReadFloatField(reader, Gff4::FieldId::AtmoDistanceMultiplier);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoSunColor))
        {
            const Math::Vector4f fallback(0.0f, 0.0f, 0.0f);
            Math::Vector4f color;
            reader.ReadFloatVector3(&color, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoSunColor),
                                    &fallback.x);
            liveAtmosphere.sunColor.r = color.x;
            liveAtmosphere.sunColor.g = color.y;
            liveAtmosphere.sunColor.b = color.z;
            needsFallbackColor = false;
        }
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoAlpha))
            liveAtmosphere.atmosphereAlpha = ReadFloatField(reader, Gff4::FieldId::AtmoAlpha);
        else
            liveAtmosphere.atmosphereAlpha = 1.0f;
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogColor))
        {
            const Math::Vector4f fallback(0.0f, 0.0f, 0.0f);
            Math::Vector4f color;
            reader.ReadFloatVector3(&color, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogColor),
                                    &fallback.x);
            liveAtmosphere.fogColor.r = color.x;
            liveAtmosphere.fogColor.g = color.y;
            liveAtmosphere.fogColor.b = color.z;
        }
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogIntensity))
            liveAtmosphere.fogIntensity = ReadFloatField(reader, Gff4::FieldId::AtmoFogIntensity);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogCap))
            liveAtmosphere.fogCap = ReadFloatField(reader, Gff4::FieldId::AtmoFogCap);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogWaterIntensity))
            liveAtmosphere.fogWaterIntensity = ReadFloatField(reader, Gff4::FieldId::AtmoFogWaterIntensity);
        else
            liveAtmosphere.fogWaterIntensity = liveAtmosphere.fogIntensity;
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogWaterCap))
            liveAtmosphere.fogWaterCap = ReadFloatField(reader, Gff4::FieldId::AtmoFogWaterCap);
        else
            liveAtmosphere.fogWaterCap = liveAtmosphere.fogCap;
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogTacticalMultiplier))
            liveAtmosphere.fogTacticalMultiplier = ReadFloatField(reader, Gff4::FieldId::AtmoFogTacticalMultiplier);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogZenith))
            liveAtmosphere.fogZenith = ReadFloatField(reader, Gff4::FieldId::AtmoFogZenith);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::MoonScale))
            liveAtmosphere.moonScale = ReadFloatField(reader, Gff4::FieldId::MoonScale);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::MoonAlpha))
            liveAtmosphere.moonAlpha = ReadFloatField(reader, Gff4::FieldId::MoonAlpha);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::MoonCloudAlpha))
            liveAtmosphere.moonCloudAlpha = ReadFloatField(reader, Gff4::FieldId::MoonCloudAlpha);
        if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::MoonRotation))
            liveAtmosphere.moonRotation = ReadFloatField(reader, Gff4::FieldId::MoonRotation);
    }
    if (needsFallbackColor)
    {
        Math::VectorUA4f color;
        Math::Vector4f defaultColor(0.0f, 0.0f, 0.0f, 0.0f);
        gff->ReadVector4ById(&color, Gff4::FieldId::EnvAreaSunlightColor, &defaultColor.x);
        float luminance = fabs(color.x) * 0.299f + fabs(color.y) * 0.587f + fabs(color.z) * 0.114f;
        if (luminance > 0.1f)
        {
            liveAtmosphere.sunColor.r = color.x;
            liveAtmosphere.sunColor.g = color.y;
            liveAtmosphere.sunColor.b = color.z;
        }
        else
        {
            liveAtmosphere.sunColor.r = 1.0f;
            liveAtmosphere.sunColor.g = 1.0f;
            liveAtmosphere.sunColor.b = 1.0f;
        }
    }
    field = gff->GetTemplateView().FindFieldById(Gff4::FieldId::CloudData);
    if (field)
    {
        Gff4::StructReader reader = gff->GetStructField(field);
        liveAtmosphere.cloudDensity = ReadFloatField(reader, Gff4::FieldId::CloudDensity);
        liveAtmosphere.cloudSharpness = ReadFloatField(reader, Gff4::FieldId::CloudSharpness);
        liveAtmosphere.cloudDepth = ReadFloatField(reader, Gff4::FieldId::CloudDepth);
        liveAtmosphere.cloudRangeMultiplier1 = ReadFloatField(reader, Gff4::FieldId::CloudRangeMultiplier1);
        liveAtmosphere.cloudRangeMultiplier2 = ReadFloatField(reader, Gff4::FieldId::CloudRangeMultiplier2);
        const Math::Vector4f fallback(0.0f, 0.0f, 0.0f);
        Math::Vector4f color;
        reader.ReadFloatVector3(&color, reader.GetTemplateView().FindFieldById(Gff4::FieldId::CloudColor), &fallback.x);
        liveAtmosphere.cloudColor.r = color.x;
        liveAtmosphere.cloudColor.g = color.y;
        liveAtmosphere.cloudColor.b = color.z;
    }
    liveAtmosphere.dirty = 1;
    areaAtmosphere = liveAtmosphere;
}

// FUNCTION: 0x005D0950
void EC::ChunkManager::ReadLightSubsets(Gff4::StructReader *reader)
{
    typedef FixedArray<int> Subset;
    typedef Gff4::StructReader::ListPointer ListPointer;
    Gff4::ListReader list;
    {
        Gff4::TemplateView view;
        reader->ReadList(&list, reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::LvlLightSubsetList));
    }
    if (!Gff4::ListCount(list))
        return;
    const unsigned int subsetCount = Gff4::ListCount(list);

    unsigned int indexCount;
    {
        unsigned int fallback = 0;
        Gff4::TemplateView view;
        Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::LvlLightSubsetTotalEntries);
        indexCount = reader->ReadDword(field, &fallback);
    }
    // The subset table and all its light indices share one allocation.
    const unsigned int bytes = subsetCount * sizeof(Subset) + indexCount * sizeof(int);
    Subset *subsets = static_cast<Subset *>(::operator new(bytes));
    void *indices = subsets + subsetCount;
    int *nextIndex = static_cast<int *>(indices);
    for (unsigned int i = 0; i < subsetCount; ++i)
    {
        Gff4::StructReader element = list.GetStructElement(i);
        Gff4::TemplateView view;
        ListPointer listRef;
        element.MakeListReader(&listRef,
                               element.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::LvlLightSubsetEntry));
        char *base = listRef.data;
        const unsigned int offset = listRef.offset;
        const unsigned int count = listRef.Count();
        Subset &subset = subsets[i];
        subset.count = count;
        if (count == 0)
        {
            subset.data = 0;
            continue;
        }
        subset.data = nextIndex;
        // The values follow the list's own count word.
        for (unsigned int j = 0; j < count; ++j)
        {
            *nextIndex++ = Gff4::ReadDwordAt(base, offset + sizeof(unsigned int) + j * sizeof(unsigned int));
        }
    }
    lightSubsets = subsets;
    lightSubsetCount = subsetCount;
}

extern const unsigned int DAT_00AF046C;

// The out-of-line lookup GetRoomIdOfCell (0x005D0E20) calls (folded in the exe with the other
// Map<int, pointer>::FindValue instances).
// FUNCTION: 0x005D0AB0 Map<int,int>::FindValue

// FUNCTION: 0x005D0B10
EC::RoomBounds &EC::RoomBoundsMap::MapFindValue(const int &key)
{
    iterator found;
    found = find(key);
    return found != end() ? found->second : defaultValue;
}

// FUNCTION: 0x005D0B70 std::_Tree<std::_Tmap_traits<int, EC::RoomBounds>>::_Buynode
// FUNCTION: 0x005D0C10 std::vector<Math::CollisionOutputParameter>::erase

// FUNCTION: 0x005D0C80
Math::Vector4f *EC::ChunkManager::GetRoomBoundsMin(Math::Vector4f *outVec3, int roomId)
{
    RoomBounds rb = roomBounds.MapFindValue(roomId);
    outVec3->CopyXYZ(&rb.minX);
    return outVec3;
}

// FUNCTION: 0x005D0D40
Math::Vector4f *EC::ChunkManager::GetRoomBoundsMax(Math::Vector4f *outVec3, int roomId)
{
    RoomBounds rb = roomBounds.MapFindValue(roomId);
    outVec3->CopyXYZ(&rb.maxX);
    return outVec3;
}

// FUNCTION: 0x005D0E00
ECBase::ECString &EC::ChunkManager::GetRoomName(int roomId)
{
    return roomBounds.MapFindValue(roomId).name;
}

// FUNCTION: 0x005D0E20
int EC::ChunkManager::GetRoomIdOfCell(int key)
{
    return roomIdOfCell.FindValue(key);
}

// FUNCTION: 0x005D0E40 std::_Tree<std::_Tmap_traits<int, EC::RoomBounds>>::_Insert
// FUNCTION: 0x005D1040 std::_Tree<std::_Tmap_traits<int, EC::RoomBounds>>::insert

// FUNCTION: 0x005D1100
bool EC::RoomBoundsMap::insert(const int &key, const RoomBounds &value)
{
    return std::map<int, RoomBounds>::insert(std::pair<const int, RoomBounds>(key, value)).second;
}

// The scalar fields read through the template: each read has its own zeroed default.
static __forceinline unsigned char ReadByteField(Gff4::StructReader &reader, unsigned int id)
{
    unsigned char value = 0;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadByte(field, &value);
}

static inline unsigned int ReadDwordField(Gff4::StructReader &reader, unsigned int id)
{
    unsigned int value = 0;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadDword(field, &value);
}

static inline float ReadFloatId(Gff4::StructReader &reader, unsigned int id)
{
    float value = 0.0f;
    return reader.ReadFloatById(id, &value);
}

// FUNCTION: 0x005D11B0 std::vector<Math::CollisionOutputParameter>::resize(unsigned int, Math::CollisionOutputParameter)

// FUNCTION: 0x005D1290
bool IAreaLayout::Load(ECBase::ECString *name, int arg2)
{
    const ECBase::ECString &layout = *name;
    layoutName = layout;
    i70 = arg2;
    res420 = Resources::Find(layout + L".arl", DAT_00AF046C);
    if (!res420.resource)
        return false;

    Gff4::ImageView image(res420.Data(), res420.Size());
    if (!image.IsValid())
        return false;

    Gff4::StructReader reader;
    image.GetRootStructReader(&reader);
    EC::ChunkManager *chunks = static_cast<EC::ChunkManager *>(this);
    chunks->ReadTreeControllers(&reader);
    chunks->ReadGlobalWindName(&reader);
    chunks->ReadAtmosphere(&reader);
    chunks->ReadLightSubsets(&reader);

    s10 = reader.ReadWStringById(Gff4::FieldId::EnvAreaSkydomeModel, ECBase::ECString());
    {
        Math::VectorUA4f out;
        Math::PointUA4f fallback(0.0f, 0.0f, 0.0f, 0.0f);
        const Math::VectorUA4f *color = reader.ReadVector4ById(&out, Gff4::FieldId::EnvAreaSunlightColor, &fallback.x);
        memcpy(&sunlightColor, color, sizeof(sunlightColor));
    }
    {
        Math::Vector4f direction;
        const Math::Vector4f defaultDirection(0.0f, 0.0f, 0.0f);
        reader.ReadFloatVector3(&direction,
                                reader.GetTemplateView().FindFieldById(Gff4::FieldId::EnvAreaSunlightDirection),
                                &defaultDirection.x);
        sunlightDirection.v = direction.v;
    }
    if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::EnvAreaSunlightColorChar))
    {
        Math::VectorUA4f out;
        Math::PointUA4f fallback(0.0f, 0.0f, 0.0f, 0.0f);
        const Math::VectorUA4f *color =
            reader.ReadVector4ById(&out, Gff4::FieldId::EnvAreaSunlightColorChar, &fallback.x);
        memcpy(&sunlightCharacterColor, color, sizeof(sunlightCharacterColor));
    }
    else
        sunlightCharacterColor = sunlightColor;

    bf0 = ReadByteField(reader, Gff4::FieldId::EnvAreaSunlightCanBeOccludedChar) != 0;
    i78 = ReadDwordField(reader, Gff4::FieldId::EnvAreaCutoffHeight);
    bool exterior = ReadByteField(reader, Gff4::FieldId::EnvAreaChunkIsChunk) != 0;
    b74 = !exterior;
    if (reader.GetTemplateView().FindFieldById(Gff4::FieldId::EnvAreaCutoffSystemEnabled))
        b74 = ReadByteField(reader, Gff4::FieldId::EnvAreaCutoffSystemEnabled) != 0;

    if (exterior)
    {
        layoutType = 1;
        ia0 = ReadDwordField(reader, Gff4::FieldId::EnvAreaChunkRowCount);
        ia4 = ReadDwordField(reader, Gff4::FieldId::EnvAreaChunkColCount);
        float width = ReadFloatField(reader, Gff4::FieldId::EnvAreaChunkWidth);
        float height = ReadFloatField(reader, Gff4::FieldId::EnvAreaChunkHeight);
        chunks->SetChunkSize(width, height);
        if (!ia0 || !ia4 || fa8 == 0.0f || fac == 0.0f)
            return false;

        Gff4::ListReader list;
        reader.ReadListById(&list, Gff4::FieldId::EnvAreaRoomList);
        int cells = ia0 * ia4;
        int count = Gff4::ListCount(list);
        int i = 0;
        if (count > 0)
        {
            unsigned int idDefault = 0;
            const wchar_t *labelDefault = 0;
            for (; i < count; ++i)
            {
                Gff4::StructReader room = list.GetStructElement(i);
                int id = room.ReadDwordById(Gff4::FieldId::EnvRoomID, &idDefault);
                const wchar_t *label = room.ReadStringById(Gff4::FieldId::EnvRoomFile, &labelDefault);
                Math::Vector4f min;
                {
                    Math::Vector4f def(0.0f, 0.0f, 0.0f);
                    room.ReadFloatVector3ById(&min, Gff4::FieldId::EnvRoomLowerLeftPoint, &def.x);
                }
                Math::Vector4f max;
                {
                    Math::Vector4f def(0.0f, 0.0f, 0.0f);
                    room.ReadFloatVector3ById(&max, Gff4::FieldId::EnvRoomUpperRightPoint, &def.x);
                }
                roomIdOfCell.Insert(i, id);
                roomBounds.insert(id, EC::RoomBounds(&min.x, &max.x, label));
            }
        }
        if (count < cells)
        {
            i = count;
            int none = -2;
            for (; i < cells; ++i)
                roomIdOfCell.Insert(i, none);
            roomBounds.insert(-2, EC::RoomBounds());
        }
        if (ReadByteField(reader, Gff4::FieldId::EnvFogEnabled))
        {
            Math::Vector4f def(0.0f, 0.0f, 0.0f);
            Math::Vector4f tmp;
            v100.v = reader.ReadFloatVector3ById(&tmp, Gff4::FieldId::EnvFogColor, &def.x)->v;
            v110.z = ReadFloatId(reader, Gff4::FieldId::EnvFogMinDistance);
            v110.x = ReadFloatId(reader, Gff4::FieldId::EnvFogMaxDistance);
            v110.y = ReadFloatId(reader, Gff4::FieldId::EnvFogMaxIntensity);
        }
    }
    else
    {
        layoutType = 2;
        Gff4::ListReader list;
        reader.ReadListById(&list, Gff4::FieldId::EnvAreaRoomList);
        unsigned int count = Gff4::ListCount(list);
        if (rooms.Size() > 0)
            rooms.DeleteAll();
        rooms.Resize(count);
        if (count > 0)
        {
            unsigned int idDefault = 0;
            const wchar_t *labelDefault = 0;
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::StructReader room = list.GetStructElement(i);
                Gff4::Field *field = room.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomID);
                unsigned int id = room.ReadDword(field, &idDefault);
                int key = id;
                field = room.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomFile);
                const wchar_t *label = room.ReadStringPtr(field, &labelDefault);
                Math::Vector4f min, max;
                const Math::Vector4f defaultMin(0.0f, 0.0f, 0.0f);
                room.ReadFloatVector3(&min, room.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomLowerLeftPoint),
                                      &defaultMin.x);
                const Math::Vector4f defaultMax(0.0f, 0.0f, 0.0f);
                room.ReadFloatVector3(&max, room.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomUpperRightPoint),
                                      &defaultMax.x);
                roomIdOfCell.entries.insert(std::pair<const int, int>(i, id));
                roomBounds.insert(key, EC::RoomBounds(min, max, label));
            }
        }
    }

    {
        Math::Vector4f value;
        const Math::Vector4f defaultValue(0.0f, 0.0f, 0.0f);
        reader.ReadFloatVector3(&value, reader.GetTemplateView().FindFieldById(Gff4::FieldId::EnvMinimapLowerLeftPoint),
                                &defaultValue.x);
        v50.v = value.v;
    }
    Gff4::TemplateView view;
    {
        Math::Vector4f value;
        const Math::Vector4f defaultValue(0.0f, 0.0f, 0.0f);
        reader.ReadFloatVector3(&value,
                                reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::EnvMinimapUpperRightPoint),
                                &defaultValue.x);
        v60.v = value.v;
    }
    // VC8 reproduces the original 0x158-byte frame with this final address-taken local.
    {
        int unused = 0;
        int *p = &unused;
        (void)p;
    }
    return true;
}

// FUNCTION: 0x005D1D40 std::vector<Math::CollisionOutputParameter>::resize(unsigned int)
// FUNCTION: 0x005D1DA0
template <> ECBase::ECDynArray<Math::CollisionOutputParameter>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count);
}

// FUNCTION: 0x005D1E00
IRoomLayout *IAreaLayout::RoomAt(Graphics::ISceneInstance *scene, const Math::Vector4f *point)
{
    IRoomLayout *room = 0;
    if (scene != 0)
    {
        Physics::IPhysicsScene *ps = scene->GetPhysicsScene(0);
        if (ps != 0)
        {
            float tz = point->z;
            float ty = point->y;
            Math::Vector4f origin(point->x, ty, tz + 2.0);
            Math::Vector4f dir(0.0f, 0.0f, -1.0f);
            ECBase::ECDynArray<Math::CollisionOutputParameter> results(0);
            ps->RaycastAllRay(&results, &origin.x, &dir.x, 0x20, 0);
            if (results.InlineSize() != 0)
            {
                for (unsigned i = 0; i < results.InlineSize(); ++i)
                {
                    int id = results[i].GetId();
                    if (id != -1)
                    {
                        if (!results[i].IsFlag())
                        {
                            room = GetRoomById(id);
                            if (room)
                                return room;
                        }
                    }
                }
            }
        }
    }
    return GetLayoutChunk();
}

// FUNCTION: 0x00AD0170 `dynamic initializer for 'ECBase::ECDynArray<Math::CollisionOutputParameter>::s_default''
// FUNCTION: 0x00AD6340 `dynamic atexit destructor for 'ECBase::ECDynArray<Math::CollisionOutputParameter>::s_default''
