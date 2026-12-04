// The original translation unit of the object 0x006A4F00..0x006A51C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

extern "C" void _ReadWriteBarrier(void);

#pragma intrinsic(_ReadWriteBarrier)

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
