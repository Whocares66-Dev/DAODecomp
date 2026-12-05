// The original translation unit of the object 0x00424090..0x0074BB10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/Morph.h"
#include "TintBlock.h"
#include "CAppearance.h"

template <> GraphicsStructures::Morph *Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Get();

#include "AnimBase.h"
#include "AnimModelLods.h"
#include "C2DASource.h"
#include "CResGFF.h"
#include "Gff4/BlockRef.h"
#include "CExoGFF.h"
#include "CCItem.h"
#include "CClientOptions.h"
#include "CRules.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "TintFile.h"
#include <math.h>
#include <string.h>
#include "CCCreature.h"

static __forceinline void *TemplateResourceAddress(const CResRef &resource)
{
    return const_cast<CResRef *>(&resource);
}

extern CRules *g_rules;

extern CClientOptions *g_ClientOptions;

namespace GraphicsStructures
{
Multithreading::SynchSafePointer<Morph> CreateWithRenderDevice(ECBase::ECString *name);

}

template __declspec(noinline) void std::vector<ECBase::ECString>::resize(size_type count);

template __declspec(noinline) void std::vector<TintBlock>::push_back(const TintBlock &value);

Graphics::IRenderableNode *FindEquipmentPartNode(CAppearance *app, AnimBase *model, unsigned char part);

static __forceinline void SetNodeHidden(Graphics::IRenderableNode *node, bool hidden)
{
    unsigned int oldFlags = node->flags;
    if (hidden)
        node->flags |= 0x400;
    else
        node->flags &= ~0x400;
    if (node->flags != oldFlags)
        node->SyncUmbraProperties(oldFlags);
}

static __forceinline void SetMorphNamed(CAppearance *appearance, const ECBase::ECString &name)
{
    appearance->SetMorphName(&name);
}

// These setters share their executable bodies with other classes.
__declspec(noinline) void CAppearance::SetBodyTintMask(int value)
{
    bodyTintMask = value;
}

#include "ECBase/ECHashParams.h"
#include "TwoDimArrayCache.h"
#include "dao_vc8_intrin.h"

typedef TwoDimArrayCache::Entry *EntryPtr;

typedef stdext::_Hash<stdext::_Hmap_traits<int, EntryPtr, ECBase::ECHashParams<int>,
                                           std::allocator<std::pair<const int, EntryPtr> >, false> >
    EntryHash;

// The exe calls these list and hash members out of line.

namespace std
{
template __declspec(noinline) list<EntryPtr>::size_type list<EntryPtr>::size()
    const; // 0x007B51E0 (folded: Stub::GetDword_0x8)

template __declspec(noinline) EntryPtr &list<EntryPtr>::front(); // 0x00697BF0

template __declspec(noinline) void list<EntryPtr>::push_back(const EntryPtr &value); // 0x00698C30

} // namespace std

__declspec(noinline) void CAppearance::SetTattooTint(int value)
{
    tattooTint = value;
}

__declspec(noinline) void CAppearance::SetHairColor(unsigned int value)
{
    hairColor = value;
}

__declspec(noinline) void CAppearance::SetBodyTint(int value)
{
    bodyTint = value;
}

__declspec(noinline) void CAppearance::SetTattoo(unsigned char value)
{
    tattoo = value;
}

__declspec(noinline) void CAppearance::SetEyesColor(unsigned int value)
{
    eyesColor = value;
}

__declspec(noinline) void CAppearance::SetSkinTint(int value)
{
    skinTint = value;
}

extern "C" void _ReadWriteBarrier(void);

static __forceinline int ReadAppearanceInt(CResGFF *gff, unsigned int *handle, char *name, int *success,
                                           unsigned int value)
{
    return gff->ReadFieldINT(handle, name, success, value);
}

template <class T> static __forceinline T Snapshot(const T &field)
{
    T value = field;
    _ReadWriteBarrier();
    return value;
}

static __forceinline void SetEmptyHeraldry(AnimBase *sink, const ECBase::ECString &name)
{
    sink->SetHeraldryMap(0, const_cast<ECBase::ECString *>(&name));
}

#include <ctype.h>
#include <stdio.h>
#include "dao_x87.h"
#include "WideStringStream.h"
#include <stdlib.h>
#include <wchar.h>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"

template <> std::wistream &std::wistream::get(wchar_t &ch);

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *, const float *, unsigned int);

}

typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StreamAttrMap;

namespace GraphicsStructures
{
int __cdecl ParseVertexElement(const wchar_t *text, int declType, unsigned char *out);

int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out);

} // namespace GraphicsStructures

namespace D3DDriver
{
unsigned int __cdecl GetVertexElementTypeSize(int type);

}

namespace ECBase
{
static __forceinline bool operator!=(ECString &a, const ECString &b)
{
    return a.operator!=(const_cast<ECString *>(&b));
}

} // namespace ECBase

static __forceinline bool StreamStringEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator==(b);
}

static __forceinline bool StreamStringNotEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator!=(b);
}

static __forceinline bool StreamAttrFound(StreamAttrMap &m, const ECBase::ECString &k)
{
    StreamAttrMap::iterator e = m.end();
    StreamAttrMap::iterator i = m.lower_bound(k);
    return i != e;
}

static __forceinline bool StreamAttrContains(StreamAttrMap &m, const ECBase::ECString &k)
{
    return !m.empty() && StreamAttrFound(m, k);
}

namespace GraphicsStructures
{
__forceinline const XMLBuilder &InitializeXMLBuilder(XMLBuilder *builder)
{
    builder->builderKind = 4;
    return *builder;
}

} // namespace GraphicsStructures

#include "Math/Float4.h"
#include "Graphics/MaterialObject.h"

template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

#include "AppearanceCache.h"
#include "VC8StringOperations.h"
#include "GdaStore.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/ZeroVector4.h"

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

template <> inline __declspec(noinline) std::vector<unsigned>::size_type std::vector<unsigned>::size() const
{
    return this->_Myfirst == 0 ? 0 : (size_type)(this->_Mylast - this->_Myfirst);
}

#include "SaveGame.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FieldIds.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "CCArea.h"
#include "CreatureProperty.h"
#include "Inventory.h"
#include "Money.h"
#include "Equipment.h"
#include "ItemIteratorHandle.h"
#include "BuildVersion.h"
#include <time.h>

template <> __forceinline ECBase::PoolCharString::~basic_string()
{
    _Tidy(true);
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

using ECBase::ECString;

using Gff4::BlockRef;

static __forceinline void SetStringById(Gff4::BlockRef &ref, unsigned int id, const ECBase::ECString &value)
{
    ref.SetStringById(id, const_cast<ECBase::ECString *>(&value));
}

static __forceinline void SetText(BlockRef &item, unsigned field, const ECString &value)
{
    item.SetStringById(field, const_cast<ECString *>(&value));
}

static __forceinline void SetInt32(Gff4::BlockRef &ref, unsigned int id, const int &value)
{
    ref.SetInt32(id, const_cast<int *>(&value));
}

static __forceinline void SetInt(BlockRef &item, unsigned field, int value)
{
    int v = value;
    item.SetInt32(field, &v);
}

static __forceinline void SetUInt(BlockRef &item, unsigned field, unsigned value)
{
    unsigned v = value;
    item.SetUInt32(field, &v);
}

static __forceinline BlockRef AppendEntry(BlockRef &list)
{
    BlockRef added, entry;
    list.AppendStructListElement(&added);
    list.GetStructListElement(&entry, list.GetListCount() - 1);
    return entry;
}

static __forceinline float PropertyValue(CreatureProperties &properties, unsigned id, bool current)
{
    float value;
    if (id < properties.size() && properties[id] != 0)
        value = current ? (*static_cast<CreatureProperty **>(properties.At(id)))->GetCurrent()
                        : (*static_cast<CreatureProperty **>(properties.At(id)))->GetTotal();
    else
        value = 0.0f;
    return value;
}

static __forceinline void SetUInt64(BlockRef &item, unsigned field, const unsigned __int64 &value)
{
    item.SetUInt64(field, const_cast<unsigned __int64 *>(&value));
}

static __forceinline SmartData::Attribute<Money *, SmartData::PointerMemberLookup> &GetMoneyAttribute(CCCreature *c)
{
    return c->inventory.Get()->money;
}

static __forceinline int GetMoneyTotal(Money *m)
{
    return m->total.Get();
}

static __forceinline void AdvanceItem(ItemIteratorHandle &it)
{
    if (it.handle)
        it.handle->Next();
}

static __forceinline bool IsStoredItem(CCItem *item, ECBase::ECDynArray<unsigned> &storedIds)
{
    for (unsigned i = 0; i < storedIds.size(); ++i)
    {
        unsigned id = item->CGameObject_data.Get();
        if (id == storedIds[i])
            return true;
    }
    return false;
}

#include "Gff4/RootedFile.h"
#include "SaveLoadProxy.h"
#include "Gff4/ListReader.h"
#include <new>
#include <vector>
#include "Gff4/Template.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/FileAccess.h"
#include "CCObject.h"
#include "WorldDatabase.h"
#include "AIMaster.h"
#include "CreatureAbilities.h"
#include "EC/WorldTimer.h"
#include "EngineServices.h"
#include "Journal.h"
#include "CreaturePropertySimple.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CAIEvent.h"
#include "CCTrigger.h"
#include "CCTriggerTrap.h"
#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioReverb.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerAudioMusicVolume.h"
#include <tinyxml.h>
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "LockerUploadRequest.h"
#ifdef CreateFile
#undef CreateFile
#endif
#ifdef CreateMetaFile
#undef CreateMetaFile
#endif

namespace
{
enum SaveKind
{
    ManualSave = 0,
    AutoSave = 1,
    QuickSave = 2,
    PostCampaignSave = 3,
};

} // namespace

extern "C" void _ReadWriteBarrier();

namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &path, bool recursive);

bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);

} // namespace ECFileAccess

extern ECBase::ECString g_emptyString;

extern unsigned int g_scriptVarTemplateSVI1;

extern unsigned int g_scriptVarTemplateSVF1;

extern unsigned int g_scriptVarTemplateSVS1;

extern unsigned int g_scriptVarTemplateSVO1;

extern unsigned int g_scriptVarTemplateSVR1;

// the cursor of ECList::front is built by a call (0x005389F0)
template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

extern "C" __int64 __cdecl _time64(__int64 *timer);

static __forceinline void AddMetaField(Gff4::Template &t, unsigned id, unsigned k)
{
    t.AddField(id, k);
}

static __forceinline void AddFieldInline(Gff4::Template &tmpl, unsigned int id, unsigned int value)
{
    tmpl.AddField(id, Gff4::FieldType(value));
}

static __forceinline void Field(Gff4::Template &t, unsigned int id)
{
    t.AddField(id, Gff4::FieldType(0xe));
}

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

template <> ECFileAccess::DirectoryEntry &ECBase::ECList<ECFileAccess::DirectoryEntry>::front();

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();

namespace Gff4
{
unsigned int __cdecl DefineModuleStruct(RootedFile *file);

unsigned int __cdecl DefinePlayerStruct(void *builder);

} // namespace Gff4

#include "CreatureProperties.h"
#include <intrin.h>
#include "ECBase/ECDynArrayOps.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

extern const double DAT_00ADE210;

static __forceinline void AddSaveField(Gff4::Template *saveTemplate, unsigned int id)
{
    saveTemplate->AddField(id, Gff4::FieldType(0xa000ffff));
}

// The out-of-line element accessor (ECDynArray<CreatureProperty*>::At
// 0x00642E20), dereferenced.
static __forceinline CreatureProperty *PropertyAt(ECBase::ECDynArray<CreatureProperty *> &properties,
                                                  unsigned int index)
{
    return *static_cast<CreatureProperty **>(properties.At(index));
}

#include "TwoDimArrayCache/Entry.h"

// FUNCTION: 0x00424090
__declspec(noinline) void CAppearance::SetUnk54(unsigned int value)
{
    dw54 = value;
}

// FUNCTION: 0x0069F6A0
TintBlock &TintBlock::operator=(const TintBlock &source)
{
    TintBlock *s = const_cast<TintBlock *>(&source);
    this->name = s->name;
    Colour(0).Math::VectorUA4f::VectorUA4f(s->Colour(0));
    Colour(1).Math::VectorUA4f::VectorUA4f(s->Colour(1));
    Colour(2).Math::VectorUA4f::VectorUA4f(s->Colour(2));
    Colour(3).Math::VectorUA4f::VectorUA4f(s->Colour(3));
    Colour(4).Math::VectorUA4f::VectorUA4f(s->Colour(4));
    Colour(5).Math::VectorUA4f::VectorUA4f(s->Colour(5));
    Colour(6).Math::VectorUA4f::VectorUA4f(s->Colour(6));
    Colour(7).Math::VectorUA4f::VectorUA4f(s->Colour(7));
    Colour(8).Math::VectorUA4f::VectorUA4f(s->Colour(8));
    Colour(9).Math::VectorUA4f::VectorUA4f(s->Colour(9));
    return *this;
}

// From src/Game/0x006A4F00_CAppearance_LoadFromCreatureTemplate.cpp
// FUNCTION: 0x006A4F00
bool __cdecl CAppearance::LoadFromCreatureTemplate(CAppearance *appearance, void *resref)
{
    struct
    {
        char bytes[20];
    } list;
    unsigned int root;
    unsigned int elem;
    int success;
    unsigned char slot;
    unsigned int index;
    CExoGFF *gff = new CExoGFF(TemplateResourceAddress(*static_cast<const ECBase::ECString *>(resref)), 0x7eb);

    if (gff->loaded == 0)
    {
        delete gff;
        return false;
    }

    gff->GetRootStruct(&root);
    ReadFromGff3(appearance, gff, &root, 0);
    CCItem item(-1, 0);

    if (gff->GetList(&list, &root, "Equip_ItemList") == 1)
    {
        index = 0;
        if (gff->GetListCount(&list) > 0)
        {
            do
            {
                gff->GetListElement(&elem, &list, index);
                success = 0;
                if (gff->ReadFieldINT(&elem, "SetNumber", &success, -1) != 1)
                {
                    slot = SlotOfInventorySlot((unsigned char)gff->GetStructType(&elem));
                    ResRef slotRes = gff->ReadFieldCResRef(&elem, "TemplateResRef", &success, CResRef(""));
                    if (success != 0)
                    {
                        if (item.CCItem::LoadTemplate((CResRef *)&slotRes, false, 0) && slot != 0xff)
                        {
                            appearance->SetSlotBaseItem(slot, item.baseItemRow);
                            static_cast<CAppearance *volatile &>(appearance)->SetSlotVariation(slot, item.variation);
                            appearance->SetSlotMaterialType(slot, item.materialType.Get());
                            appearance->SetSlotTintOverride(slot, item.tintOverride);
                            static_cast<CAppearance *volatile &>(appearance)->SetSlotHeraldry(slot, item.heraldry);
                        }
                    }
                }
                index = index + 1;
            } while (index < gff->GetListCount(&list));
        }
        delete gff;
        return true;
    }
    delete gff;
    return false;
}

// FUNCTION: 0x00747B40
void CAppearance::SetOriginalType(unsigned short type)
{
    originalAppearanceType = type;
}

// From src/Game/0x00747B50_CAppearance_SetGender.cpp
// FUNCTION: 0x00747B50
void CAppearance::SetGender(unsigned char g)
{
    if ((unsigned char)(g - 1) <= 2)
    {
        gender = g;
        return;
    }
    gender = 1;
}

// FUNCTION: 0x00747B70
void GraphicsStructures::StreamDataXMLBuilder::SetDataType(int value)
{
    dataType = value;
}

// FUNCTION: 0x00747B90
void GraphicsStructures::StreamDataXMLBuilder::SetIndexCount(int value)
{
    indexCount = value;
}

// From src/Game/0x00747BA0_CAppearance_SetMorphName.cpp
// FUNCTION: 0x00747BA0
void CAppearance::SetMorphName(const ECBase::ECString *name)
{
    int pos = name->find(L'.', 0);
    headMorphName = pos <= 0 ? *name : const_cast<ECBase::ECString *>(name)->Left(pos);
}

// From src/Game/0x00747C40_CAppearance_SetGore.cpp
// FUNCTION: 0x00747C40
void CAppearance::SetGore(float value)
{
    value = (0.0 > (value < 1.0 ? value : 1.0f)) ? 0.0f : (value < 1.0 ? value : 1.0f);
    gore[0] = value;
    gore[1] = value;
    gore[2] = value;
    gore[3] = value;
    gore[4] = value;
    gore[5] = value;
    gore[6] = value;
    headPartGore[0] = value;
    headPartGore[1] = value;
    headPartGore[2] = value;
    headPartGore[3] = value;
    headPartGore[4] = value;
    headPartGore[5] = value;
}

// From src/Game/0x00747CF0_CAppearance_GetSlotBaseItem.cpp
// FUNCTION: 0x00747CF0
unsigned short CAppearance::GetSlotBaseItem(unsigned char slot)
{
    if (slot < 7)
    {
        return slotBaseItem[slot];
    }
    return 0xffff;
}

// From src/Game/0x00747D10_CAppearance_SetSlotBaseItem.cpp
// FUNCTION: 0x00747D10
void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem)
{
    if (slot < 7)
    {
        slotBaseItem[slot] = baseItem;
    }
}

// From src/Game/0x00747D30_CAppearance_GetSlotVariation.cpp
// FUNCTION: 0x00747D30
unsigned char CAppearance::GetSlotVariation(unsigned char slot)
{
    if (slot < 7)
    {
        return slotVariation[slot];
    }
    return 0xff;
}

// From src/Game/0x00747D50_CAppearance_SetSlotVariation.cpp
// FUNCTION: 0x00747D50
void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation)
{
    if (slot < 7)
    {
        slotVariation[slot] = variation;
    }
}

// From src/Game/0x00747D70_CAppearance_GetSlotHeraldry.cpp
// FUNCTION: 0x00747D70
unsigned char CAppearance::GetSlotHeraldry(unsigned char slot)
{
    if (slot < 7)
    {
        return slotHeraldry[slot];
    }
    return 0xff;
}

// From src/Game/0x00747D90_CAppearance_SetSlotHeraldry.cpp
// FUNCTION: 0x00747D90
void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value)
{
    if (slot < 7)
    {
        slotHeraldry[slot] = value;
    }
}

// From src/Game/0x00747DB0_CAppearance_GetSlotMaterialType.cpp
// FUNCTION: 0x00747DB0
int CAppearance::GetSlotMaterialType(unsigned char slot)
{
    if (slot < 7)
    {
        return slotMaterialType[slot];
    }
    return 0xff;
}

// From src/Game/0x00747DD0_CAppearance_SetSlotMaterialType.cpp
// FUNCTION: 0x00747DD0
void CAppearance::SetSlotMaterialType(unsigned char slot, int value)
{
    if (slot < 7)
    {
        slotMaterialType[slot] = value;
    }
}

// From src/Game/0x00747DF0_CAppearance_GetSlotTintOverride.cpp
// FUNCTION: 0x00747DF0
int CAppearance::GetSlotTintOverride(unsigned char slot)
{
    if (slot < 7)
    {
        return slotTintOverride[slot];
    }
    return 0;
}

// From src/Game/0x00747E10_CAppearance_SetSlotTintOverride.cpp
// FUNCTION: 0x00747E10
void CAppearance::SetSlotTintOverride(unsigned char slot, int value)
{
    if (slot < 7)
    {
        slotTintOverride[slot] = value;
    }
}

// From src/Game/0x00747E30_CAppearance_GetSlotGore.cpp
// FUNCTION: 0x00747E30
float CAppearance::GetSlotGore(unsigned char slot)
{
    if (slot < 7)
    {
        return gore[slot];
    }
    return 0.0f;
}

// From src/Game/0x00747E50_CAppearance_SetSlotGore.cpp
// FUNCTION: 0x00747E50
void CAppearance::SetSlotGore(unsigned char slot, float value)
{
    if (slot < 7)
    {
        gore[slot] = value;
    }
}

// From src/Game/0x00747E70_CAppearance_GetHeadPartId.cpp
// FUNCTION: 0x00747E70
unsigned short CAppearance::GetHeadPartId(unsigned char part)
{
    if (part < 6)
    {
        return headPartId[part];
    }
    return 0xffff;
}

// From src/Game/0x00747E90_CAppearance_GetHeadPartVariation.cpp
// FUNCTION: 0x00747E90
unsigned char CAppearance::GetHeadPartVariation(unsigned char part)
{
    if (part < 6)
    {
        return headPartVariation[part];
    }
    return 0xff;
}

// From src/Game/0x00747EB0_CAppearance_SetHeadPartVariation.cpp
// FUNCTION: 0x00747EB0
void CAppearance::SetHeadPartVariation(unsigned char part, unsigned char value)
{
    if (part < 6)
    {
        headPartVariation[part] = value;
    }
}

// From src/Game/0x00747ED0_CAppearance_GetHeadPartGore.cpp
// FUNCTION: 0x00747ED0
float CAppearance::GetHeadPartGore(unsigned char part)
{
    if (part < 6)
    {
        return headPartGore[part];
    }
    return 0.0f;
}

// From src/Game/0x00747EF0_CAppearance_IsDifferentFrom.cpp
// FUNCTION: 0x00747EF0
int CAppearance::IsDifferentFrom(CAppearance *other)
{
    if (appearanceType != other->appearanceType || originalAppearanceType != other->originalAppearanceType ||
        gender != other->gender || bodyTintMask != other->bodyTintMask || bodyTint != other->bodyTint ||
        skinTint != other->skinTint || tattooTint != other->tattooTint || hairColor != other->hairColor ||
        eyesColor != other->eyesColor)
        return 1;

    unsigned char slot = 0;
    do
    {
        if (GetSlotVariation(slot) != other->GetSlotVariation(slot))
            return 1;
        if (GetSlotBaseItem(slot) != other->GetSlotBaseItem(slot))
            return 1;
        if (GetSlotGore(slot) != other->GetSlotGore(slot))
            return 1;
        if (GetSlotMaterialType(slot) != other->GetSlotMaterialType(slot))
            return 1;
        if (GetSlotTintOverride(slot) != other->GetSlotTintOverride(slot))
            return 1;
        slot++;
    } while (slot < 7);
    slot = 0;
    do
    {
        if (GetHeadPartVariation(slot) != other->GetHeadPartVariation(slot))
            return 1;
        if (GetHeadPartId(slot) != other->GetHeadPartId(slot))
            return 1;
        if (GetHeadPartGore(slot) != other->GetHeadPartGore(slot))
            return 1;
        slot++;
    } while (slot < 6);
    return 0;
}

// From src/Game/0x007480B0_CAppearance_IsChestClothing.cpp
// FUNCTION: 0x007480B0
bool CAppearance::IsChestClothing() const
{
    return slotBaseItem[0] == 0x26;
}

// From src/Game/0x007480C0_CAppearance_IsChestMassiveNoBoots.cpp
// FUNCTION: 0x007480C0
bool CAppearance::IsChestMassiveNoBoots() const
{
    return slotBaseItem[0] == 0x16;
}

// From src/Game/0x007480D0_CAppearance_SlotOfInventorySlot.cpp
// FUNCTION: 0x007480D0
unsigned char CAppearance::SlotOfInventorySlot(unsigned int inventorySlot)
{
    switch (inventorySlot)
    {
    case 0:
        return 3;
    case 1:
    case 2:
        return 4;
    default:
        return 0xff;
    case 4:
        return 0;
    case 5:
        return 5;
    case 6:
        return 2;
    case 7:
        return 1;
    case 8:
        return 6;
    }
}

// From src/Game/0x00748120_CAppearance_EquipmentPartName.cpp
// Built at startup (0x00AD1FF0).
static ECBase::ECString s_equipmentPartNames[7] = {L"<chest>",          L"GlovesM1", L"BootsM1", L"<main_weapon>",
                                                   L"<offhand_weapon>", L"HelmetM1", L"CloakM1"};

// FUNCTION: 0x00748120
void CAppearance::EquipmentPartName(ECBase::ECString *out, unsigned char part)
{
    if (part < 7)
    {
        ECBase::ECString &(ECBase::ECString::*assign)(const ECBase::ECString &) = &ECBase::ECString::operator=;
        (out->*assign)(s_equipmentPartNames[part]);
        return;
    }
    reinterpret_cast<ECBase::ECString *>(out)->Assign(L"");
}

// From src/Game/0x00748160_CAppearance_HeadPartName.cpp
// Built at startup (0x00AD20C0).
#pragma bss_seg(push, ".bss$hd")

static ECBase::ECString s_headPartNames[6] = {L"FaceM1", L"EyesM1", L"HairM1", L"BeardM1", L"NeckM1", L"LashesM1"};

#pragma bss_seg(pop)

// FUNCTION: 0x00748160
bool CAppearance::HeadPartName(ECBase::ECString *out, unsigned char part)
{
    if (part < 6)
    {
        *out = s_headPartNames[part];
        return true;
    }
    out->Assign(L"");
    return false;
}

// Compile the helper in the two call contexts used by CopyNeckTintToBody.
void EmitCopyTintBlockToTintMaskColors(Graphics::IRenderableNode **nodes, unsigned int count, TintBlock *tintBlock);

// FUNCTION: 0x007481A0
void __thiscall TintBlock::CopyColors(void *, TintBlock *d, TintBlock *s)
{
    d->Colour(0).Math::VectorUA4f::VectorUA4f(&s->Colour(0));
    d->Colour(1).Math::VectorUA4f::VectorUA4f(&s->Colour(1));
    d->Colour(3).Math::VectorUA4f::VectorUA4f(&s->Colour(3));
    d->Colour(4).Math::VectorUA4f::VectorUA4f(&s->Colour(4));
    d->Colour(5).Math::VectorUA4f::VectorUA4f(&s->Colour(5));
    d->Colour(2).Math::VectorUA4f::VectorUA4f(&s->Colour(2));
    d->Colour(7).Math::VectorUA4f::VectorUA4f(&s->Colour(7));
    d->Colour(8).Math::VectorUA4f::VectorUA4f(&s->Colour(8));
    d->Colour(9).Math::VectorUA4f::VectorUA4f(&s->Colour(9));
    d->Colour(6).Math::VectorUA4f::VectorUA4f(&s->Colour(6));
}

// FUNCTION: 0x00748240
void CAppearance::ClearSlots()
{
    for (unsigned char slot = 0; slot < 7; ++slot)
    {
        SetSlotBaseItem(slot, 0xffff);
        SetSlotVariation(slot, 0xff);
    }
}

// FUNCTION: 0x00748280
TintBlock::TintBlock()
{
    Colour(0).Math::VectorUA4f::VectorUA4f(&Colour(1).Math::VectorUA4f::VectorUA4f(Math::Float4::Zero()));
    Colour(2).Math::VectorUA4f::VectorUA4f(
        &Colour(5).Math::VectorUA4f::VectorUA4f(&Colour(4).Math::VectorUA4f::VectorUA4f(
            &Colour(3).Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(1.f, 1.f, 1.f, 1.f)))));
    Colour(6).Math::VectorUA4f::VectorUA4f(
        &Colour(9).Math::VectorUA4f::VectorUA4f(&Colour(8).Math::VectorUA4f::VectorUA4f(
            &Colour(7).Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(1.f, 1.f, 1.f, 1.f)))));
}

// From src/Game/0x00748370_AppearanceCache_AppearanceEntry_Load.cpp
// FUNCTION: 0x00748370
void AppearanceCache::AppearanceEntry::Load()
{
    C2DASource *table = reinterpret_cast<C2DASource *>(g_rules->gdaStore->FindTable(2));
    if (table != 0)
    {
        unsigned k = key;
        unsigned rowIndex = table->FindRow(k);
        table->GetStringByRowIndex(rowIndex, 0x500976ec, &s0C);
        table->GetStringByRowIndex(rowIndex, 0xde80b418, &s28);
        table->GetStringByRowIndex(rowIndex, 0x4375dac6, &s44);
        table->GetStringByRowIndex(rowIndex, 0xd56e6e09, &s60);
        table->GetStringByRowIndex(rowIndex, 0x367842f0, &s7C);
        table->GetBoolByRowIndex(rowIndex, 0xb0eac96b, &flag98.v);
        table->GetIntByRowIndex(rowIndex, 0x9274062d, &i9C.v);
        table->GetIntByRowIndex(rowIndex, 0x88d2a3e7, &iA0.v);
        table->GetIntByRowIndex(rowIndex, 0x744dfb70, &iA4.v);
        table->GetFloatByRowIndex(rowIndex, 0xd11fce15, &terrainTilt.pitchLimit);
        table->GetFloatByRowIndex(rowIndex, 0x9b8a2cbe, &terrainTilt.rollLimit);
        table->GetIntByRowIndex(rowIndex, 0xb6d228cd, &terrainTilt.mode);
    }
}

// From src/Game/0x007484A0_CAppearance_SetRadius.cpp
// FUNCTION: 0x007484A0
void CAppearance::SetRadius(float r)
{
    radius = r;
    float d = r + r;
    float s = d * d + height * height;
    sizeExtent = sqrtf(s);
}

// From src/Game/0x007484E0_CAppearance_SetHeight.cpp
// FUNCTION: 0x007484E0
void CAppearance::SetHeight(float h)
{
    height = h;
    float d = radius + radius;
    float s = h * h + d * d;
    sizeExtent = sqrtf(s);
}

// FUNCTION: 0x00748520
float CAppearance::ForScript_GetCreatureGoreLevel()
{
    if (g_ClientOptions != 0)
    {
        if (!g_ClientOptions->attr88.Get())
        {
            return 0.0f;
        }
    }
    return gore[0];
}

#pragma inline_depth(0)

// From src/Game/0x00748550_CAppearance_EquipmentVariationTable.cpp
// FUNCTION: 0x00748550
C2DASource *CAppearance::EquipmentVariationTable(unsigned int slot)
{
    C2DASource *result = 0;
    unsigned short baseItem = GetSlotBaseItem((unsigned char)slot);
    unsigned char variation = GetSlotVariation((unsigned char)slot);
    if (variation != 0xff && baseItem != 0xffff)
    {
        int table;
        if (g_rules->GetInt(6, baseItem, 0x43b54707, &table) == true)
        {
            GdaStore *store = g_rules->gdaStore;
            result = store->FindTable(table);
        }
    }
    else
    {
        GdaStore *store = g_rules->gdaStore;
        result = store->FindTable(0x50);
    }
    return result;
}

#pragma inline_depth()

// FUNCTION: 0x007485D0
int CAppearance::GetSlotSoundMatType(unsigned int slot)
{
    int result = -1;
    C2DASource *table = EquipmentVariationTable(slot);
    if (table != 0)
    {
        unsigned char variation = GetSlotVariation((unsigned char)slot);
        if (table->GetIntByRowId(variation, 0x35db27aa, &result) && result > 0)
        {
            return result;
        }
    }
    return -1;
}

// From src/Game/0x00748630_CAppearance_HeadVariationTable.cpp
// FUNCTION: 0x00748630
C2DASource *CAppearance::HeadVariationTable(unsigned char part)
{
    unsigned int table;
    C2DASource *result = 0;
    if (part < 6)
    {
        unsigned int column = 0;
        switch (part)
        {
        case 0:
            column = 0x72a9cf04;
            break;
        case 1:
            column = 0x8a324c1;
            break;
        case 2:
            column = 0x513675a5;
            break;
        case 3:
            column = 0x74296f4f;
            break;
        }
        unsigned short type = appearanceType;
        if (g_rules->GetInt(2, type, column, (int *)&table))
        {
            GdaStore *store = g_rules->gdaStore;
            result = store->FindTable(table);
        }
    }
    return result;
}

// From src/Game/0x007486C0_CAppearance_GetTattooMaskFile.cpp
// FUNCTION: 0x007486C0
ECBase::ECString CAppearance::GetTattooMaskFile()
{
    if (tattoo)
    {
        CRules *rules = g_rules;
        GdaStore *store = rules->gdaStore;
        C2DASource *table = store->FindTable(0x51);
        if (table)
        {
            ECBase::ECString s;
            table->GetStringByRowId(tattoo, 0xe7b466a0, &s);
            return s;
        }
    }
    return ECBase::ECString(L"");
}

// From src/Game/0x00748790_CAppearance_GetBodyTintMaskFile.cpp
// FUNCTION: 0x00748790
ECBase::ECString CAppearance::GetBodyTintMaskFile()
{
    if (bodyTintMask != 0)
    {
        CRules *rules = g_rules;
        GdaStore *store = rules->gdaStore;
        C2DASource *t = store->FindTable(0x52);
        if (t)
        {
            ECBase::ECString s;
            t->GetStringByRowId(bodyTintMask, 0xe7b466a0, &s);
            return s;
        }
    }
    return ECBase::ECString(L"");
}

// FUNCTION: 0x00748860
ECBase::ECString __cdecl TintFile::GetFileNameFromGdaRow(int row, int table)
{
    ECBase::ECString result;
    CRules *rules = g_rules;
    GdaStore *store = rules->gdaStore;
    C2DASource *src = store->FindTable(table);
    if (src != 0)
    {
        src->GetStringByRowId(row, 0xaba37ea1, &result);
    }
    return result;
}

// FUNCTION: 0x007488F0
void __thiscall TintBlock::CopySkinColor(void *, TintBlock *d, TintBlock *s)
{
    d->colourStorage[3] = s->colourStorage[3];
    d->colourStorage[7] = s->colourStorage[7];
    d->Colour(2).Math::VectorUA4f::VectorUA4f(&s->Colour(2));
    d->Colour(6).Math::VectorUA4f::VectorUA4f(&s->Colour(6));
}

// FUNCTION: 0x00748930
void __thiscall TintBlock::CopyOtherColors(void *, TintBlock *d, TintBlock *s)
{
    d->colourStorage[0] = s->colourStorage[0];
    d->colourStorage[1] = s->colourStorage[1];
    d->colourStorage[2] = s->colourStorage[2];
    d->colourStorage[4] = s->colourStorage[4];
    d->colourStorage[5] = s->colourStorage[5];
    d->colourStorage[6] = s->colourStorage[6];
    d->Colour(3).Math::VectorUA4f::VectorUA4f(&s->Colour(3));
    d->Colour(7).Math::VectorUA4f::VectorUA4f(&s->Colour(7));
    d->Colour(4).Math::VectorUA4f::VectorUA4f(&s->Colour(4));
    d->Colour(8).Math::VectorUA4f::VectorUA4f(&s->Colour(8));
    d->Colour(5).Math::VectorUA4f::VectorUA4f(&s->Colour(5));
    d->Colour(9).Math::VectorUA4f::VectorUA4f(&s->Colour(9));
}

// FUNCTION: 0x007489C0
void CAppearance::ClearInventorySlot(int invSlot, CCItem *item)
{
    unsigned char slot = SlotOfInventorySlot(invSlot);
    if (slot != 0xff)
    {
        SetSlotBaseItem(slot, 0xffff);
        SetSlotVariation(slot, 0xff);
        SetSlotHeraldry(slot, 0xff);
        SetSlotMaterialType(slot, -1);
        SetSlotTintOverride(slot, -1);
    }
    if (item && item->bodyTintMaskOverride)
    {
        SetBodyTint(originalBodyTint);
        SetBodyTintMask(originalBodyTintMask);
    }
}

// From src/Game/0x00748A40_CAppearance_SizeFromAprBase.cpp
// FUNCTION: 0x00748A40
void CAppearance::SizeFromAprBase(unsigned short type)
{
    appearanceType = type;
    float radius = 0.6f;
    float height = 1.8f;
    g_rules->GetFloat(2, type, 0xb04db298, &radius);
    if (gender == 2)
    {
        g_rules->GetFloat(2, appearanceType, 0x1b23d645, &height);
    }
    else
    {
        g_rules->GetFloat(2, appearanceType, 0xdd1f4c1, &height);
    }
    SetRadius(radius);
    SetHeight(height);
}

// From src/Game/0x00748AE0_CAppearance_ReadFromGff3.cpp
// FUNCTION: 0x00748AE0
void *__cdecl CAppearance::ReadFromGff3(CAppearance *self, CResGFF *a, unsigned int *b, void *c)
{
    void *success;
    unsigned int handle;
    unsigned int tmp;
    unsigned int elem;
    a->GetStruct((int *)&handle, b, "Appearance Data");
    ((unsigned char *)&tmp)[0] = self->gender;
    self->SetGender(a->ReadFieldBYTE(&handle, "Gender", (int *)&success, tmp));
    unsigned short at = self->appearanceType;
    int t = ReadAppearanceInt(a, &handle, "Appearance_Type", (int *)&success, (unsigned int)at);
    self->SizeFromAprBase((unsigned short)t);
    self->SetOriginalType(Snapshot(self->appearanceType));
    int v = ReadAppearanceInt(a, &handle, "BodyTintMask", (int *)&success, self->bodyTintMask);
    self->SetBodyTintMask(v);
    v = ReadAppearanceInt(a, &handle, "BodyTint", (int *)&success, self->bodyTint);
    self->SetBodyTint(v);
    self->originalBodyTint = Snapshot(self->bodyTint);
    _ReadWriteBarrier();
    self->originalBodyTintMask = Snapshot(self->bodyTintMask);
    v = ReadAppearanceInt(a, &handle, "SkinTint", (int *)&success, self->skinTint);
    self->SetSkinTint(v);
    v = ReadAppearanceInt(a, &handle, "TattooTint", (int *)&success, self->tattooTint);
    self->SetTattooTint(v);
    unsigned int eyes = ReadAppearanceInt(a, &handle, "EyesColor", (int *)&success, self->eyesColor);
    self->SetEyesColor(eyes);
    int hair = ReadAppearanceInt(a, &handle, "HairColor", (int *)&success, self->hairColor);
    self->SetHairColor(hair);
    ((unsigned char *)&tmp)[0] = self->tattoo;
    self->SetTattoo(a->ReadFieldBYTE(&handle, "Tattoo", (int *)&success, tmp));
    {
        self->SetMorphName(&a->ReadFieldCExoString(&handle, "HeadMorph", (int *)&success, self->headMorphName));
    }
    char list[20];
    a->GetList(list, &handle, "PartList");
    if (a->GetListCount(list) < 6)
        tmp = a->GetListCount(list);
    else
        tmp = 6;
    unsigned int n = tmp;
    unsigned char index = 0;
    if (index < n)
    {
        do
        {
            if (a->GetListElement(&elem, list, index) == 1)
            {
                unsigned int part = a->GetStructType(&elem);
                self->SetHeadPartVariation((unsigned char)part,
                                           a->ReadFieldBYTE(&elem, "PartVariation", (int *)&success,
                                                            self->GetHeadPartVariation((unsigned char)part)));
            }
            index = index + 1;
        } while (index < n);
    }
    return success;
}

// From src/Game/0x00748DA0_CAppearance_SetSlotFromItem.cpp
// FUNCTION: 0x00748DA0
void CAppearance::SetSlotFromItem(unsigned int inv_slot, const void *item_)
{
    const CCItem *item = static_cast<const CCItem *>(item_);
    unsigned char variation = item->variation;
    unsigned char value = item->heraldry;
    int value_01 = const_cast<CCItem *>(item)->materialType.Get();
    int value_00 = item->tintOverride;
    unsigned char slot = SlotOfInventorySlot(inv_slot);
    if (slot != 0xff)
    {
        SetSlotBaseItem(slot, item->baseItemRow);
        SetSlotVariation(slot, variation);
        SetSlotHeraldry(slot, value);
        SetSlotMaterialType(slot, value_01);
        SetSlotTintOverride(slot, value_00);
    }
    int v = item->bodyTintMaskOverride;
    if (v != 0)
    {
        SetBodyTint(item->bodyTintOverride);
        SetBodyTintMask(v);
    }
}

// FUNCTION: 0x00748E60
int CAppearance::ReadFields(void *a, void *b, void *c)
{
    ReadFromGff3(this, static_cast<CResGFF *>(a), static_cast<unsigned int *>(b), c);
    loaded = true;
    return 1;
}

// FUNCTION: 0x00748E90
void CAppearance::SaveToStruct(void *saveStruct)
{
    unsigned int tmp;
    Gff4::BlockRef *blk = (Gff4::BlockRef *)saveStruct;
    if (blk->HasField(0x3fc1))
    {
        tmp = appearanceType;
        blk->SetUInt16(0x3fc1, (unsigned short *)&tmp);
    }
    if (blk->HasField(0x3fc7))
    {
        tmp = originalAppearanceType;
        blk->SetUInt16(0x3fc7, (unsigned short *)&tmp);
    }
    if (blk->HasField(0x3fc2))
    {
        *(unsigned char *)&tmp = gender;
        blk->SetUInt8(0x3fc2, &tmp);
    }
    if (blk->HasField(0x3fc4))
    {
        *(float *)&tmp = ForScript_GetCreatureGoreLevel();
        blk->SetFloat(0x3fc4, (float *)&tmp);
    }
    if (blk->HasField(0x3fc5))
    {
        *(unsigned char *)&tmp = decapitated;
        blk->SetUInt8(0x3fc5, &tmp);
    }
    if (blk->HasField(0x3fc6))
    {
        Gff4::BlockRef local_c;
        blk->GetStructFieldRef(&local_c, 0x3fc6);
        if (local_c.block != 0)
        {
            local_c.ResizeList(7);
            unsigned char slot = 0;
            unsigned int index = 0;
            do
            {
                *(unsigned char *)&tmp = GetSlotHeraldry(slot);
                local_c.SetListUInt8(index, (unsigned char *)&tmp);
                slot = slot + 1;
                index = index + 1;
            } while (slot < 7);
        }
    }
    if (blk->HasField(0x3fc8))
    {
        if (headMorphName.operator!=(L"Head_Morph"))
        {
            blk->SetStringById(0x3fc8, &headMorphName);
        }
    }
}

// From src/Game/0x00749020_CAppearance_GenderLetter.cpp
// FUNCTION: 0x00749020
wchar_t CAppearance::GenderLetter(unsigned char param_1)
{
    ECBase::ECString s("m");
    if (g_rules->GetString(0x5c, param_1, 0x57246f5c, &s) == true)
    {
        return *s.c_str();
    }
    return *s.c_str();
}

// From src/Game/0x007490D0_CAppearance_GetModelKind.cpp
// FUNCTION: 0x007490D0
unsigned int CAppearance::GetModelKind(unsigned char original)
{
    unsigned int type = appearanceType;
    unsigned int kind = 0;
    if (original != 0)
    {
        type = originalAppearanceType;
    }
    if (type == 0)
    {
        kind = 1;
    }
    else
    {
        ECBase::ECString name;
        if (g_rules->GetString(2, type, 0x5d092182, &name))
        {
            unsigned short c = *name.ToLowerAscii().c_str();
            switch (c)
            {
            case 0x73:
                kind = 1;
                break;
            case 0x77:
                kind = 2;
                break;
            case 0x68:
                kind = 4;
                break;
            case 0x70:
                kind = 8;
                break;
            }
        }
    }
    return kind;
}

// FUNCTION: 0x00749200
ECBase::ECString CAppearance::VariationModelName(C2DASource *table, unsigned char variation)
{
    ECBase::ECString result;
    ECBase::ECString tmp;

    table->GetStringByRowId(variation, 0x5d092182, &tmp);
    if (tmp.length() != 0)
    {
        result.append(tmp.c_str());
    }
    table->GetStringByRowId(variation, 0xab6204fb, &tmp);
    if (tmp.length() != 0)
    {
        result.append("_");
        result.append(tmp.c_str());
    }
    table->GetStringByRowId(variation, 0x1cc6f842, &tmp);
    if (tmp.length() != 0)
    {
        result.append(tmp.c_str());
    }
    if (result.length() != 0)
    {
        ECBase::ECString x;
        ECBase::ECString y;
        if (g_rules->GetString(2, GetAppearanceType(), 0x364f5082, &x) == 1)
        {
            if (g_rules->GetString(2, GetAppearanceType(), 0x7b02eb1a, &y) == 1 && y.length() != 0)
            {
                ECBase::ECString::Format(&tmp, L"%hc%hc_", x._Ptr_at_clamped(0), y._Ptr_at_clamped(0));
            }
            else
            {
                union {
                    unsigned int word;
                    unsigned char byte;
                } g;
                g.byte = gender;
                const wchar_t *xs = x.c_str();
                ECBase::ECString::Format(&tmp, L"%hc%hc_", (unsigned int)xs[0], (unsigned int)GenderLetter(g.word));
            }
            result = tmp + result;
        }
    }
    return result;
}

// FUNCTION: 0x007494D0
void CAppearance::ApplySkinTintToParts(TintBlock tint, ECBase::ECDynArray<TintBlock> *parts)
{
    for (unsigned int i = 0; i < parts->size(); ++i)
        TintBlock::CopySkinColor(this, &(*parts)[i], &tint);
}

// From src/Resources/0x00749590_TwoDimArrayCache_DeleteEntries.cpp
// FUNCTION: 0x00749590
void TwoDimArrayCache::DeleteEntries()
{
    std::list<EntryPtr> *list = reinterpret_cast<std::list<EntryPtr> *>(this);
    for (std::list<EntryPtr>::iterator i = list->begin(); i != list->end(); ++i)
    {
        EntryPtr e = *i;
        if (e)
            e->Destroy(1);
    }
    list->clear();
}

// FUNCTION: 0x00749600
bool TintFile::Load(TintBlock *block, ECBase::ECString *name)
{
    if (!name->empty())
    {
        Resources res = Resources::Find(*name, DAT_00AF046C);
        if (res.resource != 0)
        {
            Gff4::ImageView view;
            unsigned int size = res.Size();
            view.data = res.Data();
            view.size = size;
            if (view.IsValid())
            {
                struct Locals
                {
                    Gff4::StructReader reader;
                    Math::Float4 one;
                    Math::Vector4f out;
                } locals;
                view.GetRootStructReader(&locals.reader);

                block->Colour(0).Math::VectorUA4f::VectorUA4f(*(Math::Vector4f *)locals.reader.ReadFloatVector4ById(
                    &locals.one, 0x36b8, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x)));
                block->Colour(1).Math::VectorUA4f::VectorUA4f(*(Math::Vector4f *)locals.reader.ReadFloatVector4ById(
                    &locals.one, 0x36b9, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x)));

                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(3).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 14000, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(4).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b1, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(5).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b2, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(2).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b6, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(7).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b3, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(8).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b4, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(9).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b5, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(6).Math::VectorUA4f::VectorUA4f(
                    *(Math::Vector4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b7, &locals.one.x));
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x007498F0
bool TintFile::LoadFromGdaRow(TintBlock *block, int row, int tableId)
{
    ECBase::ECString name = GetFileNameFromGdaRow(row, tableId);
    if (!name.empty())
    {
        return Load(block, &name);
    }
    return false;
}

// FUNCTION: 0x007499B0
bool TintFile::LoadFromGdaRowAndMerge(TintBlock *out, int row, int tableId, Merge mergeFn)
{
    ECBase::ECString name = GetFileNameFromGdaRow(row, tableId);
    if (!name.empty())
    {
        TintBlock block;
        if (Load(&block, &name))
        {
            if (mergeFn != 0)
            {
                mergeFn(this, out, &block);
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00749AE0
bool TintFile::LoadMaterialTypeTint(TintBlock *out, int row)
{
    if (row == 0)
    {
        return true;
    }
    // CopyColors uses the same two stack arguments and ignores the ECX receiver.
    return LoadFromGdaRowAndMerge(out, row, 0x59, &TintBlock::CopyColors);
}

// FUNCTION: 0x00749B10
bool TintFile::LoadTintOverride(TintBlock *out, int row)
{
    if (row == 0)
    {
        return true;
    }
    return LoadFromGdaRowAndMerge(out, row, 0x57, &TintBlock::CopyColors);
}

// FUNCTION: 0x00749B40
bool CAppearance::LoadSkinTint(void *dest)
{
    bool ok = true;
    if (static_cast<int>(skinTint) > 0)
    {
        ok = reinterpret_cast<TintFile *>(this)->LoadFromGdaRowAndMerge(static_cast<TintBlock *>(dest), skinTint, 0x55,
                                                                        &TintBlock::CopySkinColor);
    }
    return ok;
}

// FUNCTION: 0x00749B60
bool CAppearance::LoadTattooTint(void *dest)
{
    return reinterpret_cast<TintFile *>(this)->LoadFromGdaRowAndMerge(static_cast<TintBlock *>(dest), tattooTint, 0x56,
                                                                      &TintBlock::CopyOtherColors);
}

// FUNCTION: 0x00749B80
bool CAppearance::LoadBodyTint(void *dest)
{
    return reinterpret_cast<TintFile *>(this)->LoadFromGdaRowAndMerge(static_cast<TintBlock *>(dest), bodyTint, 0x58,
                                                                      &TintBlock::CopyColors);
}

// FUNCTION: 0x00749BA0
bool CAppearance::LoadEyeTint(void *dest)
{
    return reinterpret_cast<TintFile *>(this)->LoadFromGdaRow(static_cast<TintBlock *>(dest), eyesColor, 0x53);
}

// Keep these scalar stores in order before the tint block is constructed.
static __forceinline void InitializeAppearanceState(volatile CAppearance &appearance)
{
    appearance.f40 = 0.0f;
    appearance.f44 = 0.0f;
    appearance.f48 = 0.0f;
    appearance.gender = 0;
    appearance.radius = 0.0f;
    appearance.dw54 = 0;
    appearance.height = 0.0f;
    appearance.appearanceType = 0;
    appearance.sizeExtent = 0.0f;
    appearance.originalAppearanceType = 0;
    appearance.loaded = false;
    appearance.decapitated = 0;
}

// From src/Game/0x00749BC0_CAppearance_LoadHairTint.cpp
// FUNCTION: 0x00749BC0
bool CAppearance::LoadHairTint(void *dest)
{
    return reinterpret_cast<TintFile *>(this)->LoadFromGdaRow(static_cast<TintBlock *>(dest), hairColor, 0x54);
}

// From src/Game/0x00749BE0_CAppearance_LoadSlotTints.cpp
// FUNCTION: 0x00749BE0
bool CAppearance::LoadSlotTints(void *record, unsigned int slot)
{
    bool bVar1;
    bool bVar2;
    int iVar3;

    iVar3 = GetSlotMaterialType((unsigned char)slot);
    bVar1 = reinterpret_cast<TintFile *>(this)->LoadMaterialTypeTint(static_cast<TintBlock *>(record), iVar3);
    iVar3 = GetSlotTintOverride((unsigned char)slot);
    bVar2 = reinterpret_cast<TintFile *>(this)->LoadTintOverride(static_cast<TintBlock *>(record), iVar3);
    if (bVar2 && bVar1)
    {
        return true;
    }
    return false;
}

// From src/Game/0x00749C30_CAppearance_CAppearance.cpp
// FUNCTION: 0x00749C30
CAppearance::~CAppearance()
{
    loaded = false;
}

// From src/Resources/0x00749D10_TwoDimArrayCache_TwoDimArrayCache.cpp
// FUNCTION: 0x00749D10
TwoDimArrayCache::~TwoDimArrayCache()
{
    reinterpret_cast<TwoDimArrayCache *>(&entryList)->DeleteEntries();
}

// FUNCTION: 0x00749FA0
void __cdecl SaveGame::AddAppearanceCommonFields(Gff4::Template *tmpl, void *)
{
    AddFieldInline(*tmpl, Gff4::FieldId::SavegameAppearanceGore, 8);
    AddFieldInline(*tmpl, Gff4::FieldId::SavegameAppearanceDecapitated, 0);
    AddFieldInline(*tmpl, Gff4::FieldId::SavegameAppearanceItemHeraldryVariation, 0x80000000);
}

// FUNCTION: 0x00749FF0
unsigned int __cdecl SaveGame::MakeAppearanceCreatureTemplate(void *writer)
{
    Gff4::Template t(0x31435041);
    AddAppearanceCommonFields(&t, writer);
    return ((Gff4::RootedFile *)writer)->AddTemplate(&t);
}

// FUNCTION: 0x0074A080
void __cdecl SaveGame::AddAppearancePoolFields(Gff4::Template *tmpl, void *writer)
{
    AddAppearanceCommonFields(tmpl, writer);
    AddFieldInline(*tmpl, Gff4::FieldId::SavegameAppearanceType, 2);
    AddFieldInline(*tmpl, Gff4::FieldId::SavegameAppearanceOriginalType, 2);
    AddFieldInline(*tmpl, Gff4::FieldId::SavegameAppearanceGender, 0);
}

// FUNCTION: 0x0074A0E0
unsigned int __cdecl SaveGame::MakeAppearancePoolTemplate(void *writer)
{
    Gff4::Template tmpl(0x314C5041);
    AddAppearancePoolFields(&tmpl, writer);
    return static_cast<Gff4::RootedFile *>(writer)->AddTemplate(&tmpl);
}

// FUNCTION: 0x0074A170
void __cdecl SaveGame::AddAppearanceHeroFields(Gff4::Template *tmpl, void *writer)
{
    AddAppearancePoolFields(tmpl, writer);
    AddFieldInline(*tmpl, Gff4::FieldId::SavegameAppearanceMorphName, 0xe);
}

// FUNCTION: 0x0074A1A0
unsigned int __cdecl SaveGame::MakeAppearanceHeroTemplate(void *writer)
{
    Gff4::Template t(0x31505041);
    AddAppearanceHeroFields(&t, writer);
    return ((Gff4::RootedFile *)writer)->AddTemplate(&t);
}

// FUNCTION: 0x0074A230 TwoDimArrayCache::Entry::~Entry
void TwoDimArrayCache_EmitEntryVftable(TwoDimArrayCache::Entry *entry)
{
    entry->TwoDimArrayCache::Entry::~Entry();
}

// From src/Game/0x0074A260_AppearanceCache_AppearanceEntry_AppearanceEntry.cpp
// FUNCTION: 0x0074A260
AppearanceCache::AppearanceEntry::AppearanceEntry()
{
}

// From src/Game/0x0074A320_AppearanceCache_CreateEntry.cpp
// FUNCTION: 0x0074A320
AppearanceCache::AppearanceEntry *AppearanceCache::CreateEntry()
{
    return new AppearanceEntry();
}

AppearanceCache g_appearanceCache;

class __declspec(novtable) AppearanceCache::AppearanceEntry;

// From src/Game/0x0074A390_AppearanceCache_AppearanceEntry_AppearanceEntry.cpp
// FUNCTION: 0x0074A390
AppearanceCache::AppearanceEntry::~AppearanceEntry()
{
}
// FUNCTION: 0x0074A440
CAppearance::CAppearance()
    : bodyTintMask(0), originalBodyTintMask(0), skinTint(0), bodyTint(0), originalBodyTint(0), tattooTint(0),
      hairColor(0), eyesColor(0), helmetFullFace((InitializeAppearanceState(*this), false)), field0x128(0)
{
    memset(slotBaseItem, 0xff, sizeof(slotBaseItem));
    memset(slotVariation, 0xff, sizeof(slotVariation));
    memset(slotHeraldry, 0xff, sizeof(slotHeraldry));
    memset(slotMaterialType, 0xff, sizeof(slotMaterialType));
    memset(slotTintOverride, 0xff, sizeof(slotTintOverride));
    memset(gore, 0, sizeof(gore));
    memset(headPartId, 0xff, sizeof(headPartId));
    memset(headPartVariation, 0xff, sizeof(headPartVariation));
    memset(headPartGore, 0, sizeof(headPartGore));
}

// FUNCTION: 0x0074A610
void CAppearance::CopyFrom(CAppearance *src)
{
    unsigned char slot;
    SizeFromAprBase(src->appearanceType);
    SetOriginalType(src->originalAppearanceType);
    SetGender(src->gender);
    SetUnk54(src->dw54);
    SetGore(src->ForScript_GetCreatureGoreLevel());
    SetBodyTintMask(src->bodyTintMask);
    SetBodyTint(src->bodyTint);
    SetSkinTint(src->skinTint);
    SetTattooTint(src->tattooTint);
    SetTattoo(src->tattoo);
    SetHairColor(src->hairColor);
    SetEyesColor(src->eyesColor);
    SetMorphName(&src->headMorphName);
    decapitated = src->decapitated;
    SetHeight(src->height);
    SetRadius(src->radius);
    field0x128 = src->field0x128;
    tintBlock.operator=(src->tintBlock);
    helmetFullFace = src->helmetFullFace;
    for (slot = 0; slot < 7; slot++)
    {
        SetSlotBaseItem(slot, src->slotBaseItem[slot]);
        SetSlotVariation(slot, src->slotVariation[slot]);
        SetSlotHeraldry(slot, src->slotHeraldry[slot]);
        SetSlotMaterialType(slot, src->slotMaterialType[slot]);
        SetSlotTintOverride(slot, src->slotTintOverride[slot]);
    }
    slot = 0;
    do
    {
        SetHeadPartVariation(slot, src->headPartVariation[slot]);
        ++slot;
    } while (slot < 6);
    morphRef.operator=(src->morphRef);
    loaded = true;
}

// FUNCTION: 0x0074A7C0
void *CAppearance::GetHeadMorph(bool loadNow)
{
    using namespace GraphicsStructures;
    if (morphRef.target == 0 && headMorphName.size() != 0)
    {
        if (loadNow)
        {
            GraphicsStructuresManager *manager = GraphicsStructures::GetManager();
            morphRef =
                reinterpret_cast<const Multithreading::SynchSafePointer<void> &>(manager->GetMorph(&headMorphName));
        }
        else
        {
            morphRef = reinterpret_cast<const Multithreading::SynchSafePointer<void> &>(
                CreateWithRenderDevice(&headMorphName));
        }
    }
    return &morphRef;
}

// FUNCTION: 0x0074A890
int CAppearance::LoadFromStruct(void *saveStruct)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(saveStruct);
    if (block->HasField(0x3fc1))
    {
        short fallback = static_cast<short>(appearanceType);
        SizeFromAprBase(block->GetUInt16(0x3fc1, &fallback));
        const unsigned int appearanceRow = dw54;
        int original = 0;
        g_rules->GetInt(5, appearanceRow, 0x52bea01, &original);
        SetOriginalType(original ? original : GetAppearanceType());
    }
    if (block->HasField(0x3fc7))
    {
        short fallback = static_cast<short>(appearanceType);
        unsigned short original = block->GetUInt16(0x3fc7, &fallback);
        if (original)
            SetOriginalType(original);
    }
    if (block->HasField(0x3fc2))
    {
        unsigned char fallback = gender;
        SetGender(block->GetUInt8(0x3fc2, &fallback));
    }
    if (block->HasField(0x3fc4))
    {
        SetGore(block->GetFloat(0x3fc4, ForScript_GetCreatureGoreLevel()));
    }
    if (block->HasField(0x3fc5))
    {
        unsigned char fallback = decapitated;
        decapitated = block->GetUInt8(0x3fc5, &fallback) != 0;
    }
    if (block->HasField(0x3fc6))
    {
        memset(slotHeraldry, 0xff, sizeof(slotHeraldry));
        Gff4::BlockRef list;
        block->GetStructFieldRef(&list, 0x3fc6);
        if (list.block)
        {
            for (unsigned char slot = 0; slot < 7; ++slot)
                SetSlotHeraldry(slot, list.GetListElementByte(slot));
        }
    }
    if (block->HasField(0x3fc8))
    {
        ECBase::ECString name = block->GetStringById(0x3fc8, L"");
        if (!name.empty())
        {
            Multithreading::SynchSafePointer<void> cleared(0);
            morphRef = cleared;
            SetMorphName(&name);
        }
    }
    return 1;
}

static __forceinline ECBase::ECDynArray<ECBase::ECString> *MorphPartNames(GraphicsStructures::Morph *morph)
{
    return &morph->partNames;
}

// FUNCTION: 0x0074AB40
ECBase::ECString CAppearance::PartModelName(unsigned int partIndex, int head, bool useDefault)
{
    unsigned char part = static_cast<unsigned char>(partIndex);
    ECBase::ECString name, race;
    if (head == 1)
    {
        typedef Multithreading::SynchSafePointer<GraphicsStructures::Morph> MorphHandle;
        MorphHandle morph(*static_cast<const MorphHandle *>(GetHeadMorph(useDefault)));
        if (morph.target)
        {
            ECBase::ECDynArray<ECBase::ECString> *names = MorphPartNames(morph.Get());
            unsigned count = names->InlineSize();
            if (part < count)
            {
                name = *static_cast<ECBase::ECString *>(names->At(part));
                if (name.EndsWithNoCase(L"_0", 2) || name.EndsWithNoCase(L"_1", 2) || name.EndsWithNoCase(L"_2", 2) ||
                    name.EndsWithNoCase(L"_3", 2))
                    name.resize(name.size() - 2);
                return name;
            }
        }
    }
    if (g_rules->GetString(2, GetAppearanceType(), 0x5d092182, &race) == true)
    {
        switch (race.ToLowerAscii()[0])
        {
        case L's':
        case L'w':
            g_rules->GetString(2, GetAppearanceType(), 0xfd8403d5, &name);
            break;
        case L'h':
            if (head == 0)
            {
                g_rules->GetString(2, GetAppearanceType(), 0xfd8403d5, &name);
            }
            else
            {
                C2DASource *table = HeadVariationTable(part);
                unsigned char variation = GetHeadPartVariation(part);
                if (table && variation != 0xff)
                    name = VariationModelName(table, variation);
            }
            break;
        case L'p':
            if (part != 0xff)
            {
                C2DASource *table;
                unsigned char variation;
                if (head == 1)
                {
                    table = HeadVariationTable(part);
                    variation = GetHeadPartVariation(part);
                }
                else
                {
                    table = EquipmentVariationTable(partIndex);
                    variation = GetSlotVariation(part);
                    if (variation == 0xff)
                        variation = part;
                }
                if (table)
                    name = VariationModelName(table, variation);
            }
            break;
        }
    }
    return name;
}

// FUNCTION: 0x0074B010
bool CAppearance::HeadModels(ECBase::ECDynArray<ECBase::ECString> *names, bool flag, bool fixed)
{
    using ECBase::ECString;
    if (fixed)
        names->resize(6);

    ECString model;
    bool helmet = false;
    unsigned short item = GetSlotBaseItem(5);
    unsigned char variation = GetSlotVariation(5);
    ECString suffix;
    g_rules->GetString(2, GetAppearanceType(), 0xdc9c928d, &suffix);
    if (suffix.size() > 0)
    {
        ECString race, prefix, sex;
        g_rules->GetString(2, GetAppearanceType(), 0x364f5082, &race);
        if (g_rules->GetString(2, GetAppearanceType(), 0x7b02eb1a, &sex) == true && sex.size())
        {
            ECString::Format(&prefix, L"%hc%hc_", *race.c_str(), *sex.c_str());
        }
        else
        {
            union {
                unsigned int word;
                unsigned char byte;
            } g;
            g.byte = gender;
            ECString::Format(&prefix, L"%hc%hc_", *race.c_str(), GenderLetter(g.word));
        }
        ECString::Format(&model, L"%s%s", prefix.c_str(), suffix.c_str());
        if (fixed)
            *static_cast<ECString *>(names->At(4)) = model;
        else
            names->push_back(model);
    }

    ECString type;
    g_rules->GetString(2, GetAppearanceType(), 0x5d092182, &type);
    if (variation != 0xff && item != 0xffff && type.ToLowerAscii()[0] == L'p')
    {
        helmet = true;
        model = PartModelName(5, false, true);
        if (model.size())
            names->push_back(model);
        int table;
        if (g_rules->GetInt(6, item, 0x43b54707, &table) == true)
        {
            int full = 0;
            g_rules->GetInt(table, variation, 0xea1105a5, &full);
            helmetFullFace = full != 0;
        }
    }
    else
    {
        helmetFullFace = false;
    }

    if (helmetFullFace == true)
    {
        model = PartModelName(1, true, flag);
        model = model.Left(model.size() - 1) + "2" + model.Right(1);
        if (model.size())
        {
            if (fixed)
                *static_cast<ECString *>(names->At(1)) = model;
            else
                names->push_back(model);
        }
    }
    else
    {
        model = PartModelName(1, true, flag);
        if (model.size())
        {
            if (fixed)
                *static_cast<ECString *>(names->At(1)) = model;
            else
                names->push_back(model);
        }
        model = PartModelName(0, true, flag);
        if (model.size())
        {
            if (fixed)
                *static_cast<ECString *>(names->At(0)) = model;
            else
                names->InsertAt(model, 0);
        }
        model = PartModelName(3, true, flag);
        if (model.size())
        {
            if (fixed)
                *static_cast<ECString *>(names->At(3)) = model;
            else
                names->push_back(model);
        }
        if (!helmet)
        {
            model = PartModelName(2, true, flag);
            if (model.size())
            {
                if (fixed)
                    *static_cast<ECString *>(names->At(2)) = model;
                else
                    names->push_back(model);
            }
        }
        model = PartModelName(5, true, flag);
        if (model.size())
        {
            if (fixed)
                *static_cast<ECString *>(names->At(5)) = model;
            else
                names->push_back(model);
        }
    }
    return true;
}

// FUNCTION: 0x0074B7E0
bool CAppearance::BodyModels(std::vector<ECBase::ECString> *names, ECBase::ECDynArray<TintBlock> *tints)
{
    ECBase::ECString e8;
    unsigned char count = 3;
    if (IsChestClothing())
    {
        count = 1;
    }
    else if (IsChestMassiveNoBoots())
    {
        count = 2;
    }
    union {
        unsigned int value;
        unsigned char byte;
    } slot;
    slot.byte = 0;
    if (slot.byte < count)
    {
        do
        {
            e8 = PartModelName(slot.value, 0, true);
            if (e8.size() != 0)
            {
                names->push_back(e8);
                TintBlock cc;
                LoadSlotTints(&cc, slot.value);
                EquipmentPartName(&cc.name, (unsigned char)slot.value);
                tints->push_back(cc);
            }
            slot.byte++;
        } while (slot.byte < count);
    }
    e8 = PartModelName(4, 0, true);
    if (e8.size() != 0)
    {
        TintBlock cc;
        LoadSlotTints(&cc, 4);
        EquipmentPartName(&cc.name, (unsigned char)4);
        tints->push_back(cc);
    }
    e8 = PartModelName(5, 0, true);
    if (e8.size() != 0)
    {
        TintBlock cc;
        LoadSlotTints(&cc, 5);
        EquipmentPartName(&cc.name, (unsigned char)5);
        tints->push_back(cc);
    }
    return true;
}

// FUNCTION: 0x0074BA60
void CAppearance::ResetHead()
{
    bool on = true;
    Multithreading::SynchSafePointer<void> local(0);
    morphRef = local;
    SetMorphNamed(this, L"");
    headPartVariation[0] = on;
    headPartVariation[1] = on;
    headPartVariation[2] = on;
}

static __forceinline void CopyPartState(CAppearance &dst, const CAppearance &src)
{
    memcpy(dst.slotBaseItem, src.slotBaseItem, sizeof(dst.slotBaseItem));
    memcpy(dst.slotVariation, src.slotVariation, sizeof(dst.slotVariation));
    memcpy(dst.slotHeraldry, src.slotHeraldry, sizeof(dst.slotHeraldry));
    memcpy(dst.slotMaterialType, src.slotMaterialType, sizeof(dst.slotMaterialType));
    memcpy(dst.slotTintOverride, src.slotTintOverride, sizeof(dst.slotTintOverride));
    memcpy(dst.gore, src.gore, sizeof(dst.gore));
    memcpy(dst.headPartId, src.headPartId, sizeof(dst.headPartId));
    memcpy(dst.headPartVariation, src.headPartVariation, sizeof(dst.headPartVariation));
    memcpy(dst.headPartGore, src.headPartGore, sizeof(dst.headPartGore));
}
