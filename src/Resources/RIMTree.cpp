// The original translation unit of the object 0x00A58300..0x00A59E10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "RIMTreeManager.h"
#include "RimLoadedMessage.h"
#include "RimUnloadedMessage.h"
#include "Gff4/StructReader.h"
#include "ECResMan/ResMan.h"
#include <stddef.h>

namespace
{
typedef RIMTreeManager StdLayoutClass0;

typedef char StdOffset0_rootTree[offsetof(StdLayoutClass0, rootTree) == 0x8 ? 1 : -1];

typedef char StdOffset0_loadedTrees[offsetof(StdLayoutClass0, loadedTrees) == 0xC ? 1 : -1];

typedef char StdOffset0_loadingTrees[offsetof(StdLayoutClass0, loadingTrees) == 0x1C ? 1 : -1];

typedef char StdOffset0_queuedTrees[offsetof(StdLayoutClass0, queuedTrees) == 0x2C ? 1 : -1];

typedef char StdOffset0_unloadingTrees[offsetof(StdLayoutClass0, unloadingTrees) == 0x3C ? 1 : -1];

typedef char StdOffset0_unloadTimer[offsetof(StdLayoutClass0, unloadTimer) == 0x4C ? 1 : -1];

typedef char StdOffset0_childTrees[offsetof(StdLayoutClass0, childTrees) == 0x50 ? 1 : -1];

} // namespace

#include "ECFileAccess/Aliases.h"
#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Gff4/ImageView.h"

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

// FUNCTION: 0x00A58300
ECBase::ECDynArray<ECBase::ECString> *RIMTree::GetAddress_0x48()
{
    return &rimNames;
}

// FUNCTION: 0x00A58330
RimLoadedMessage::RimLoadedMessage(const ECBase::ECString &name) : Messages::GameMessage(), rimName(name)
{
}

// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(const ECBase::ECString &n) : name(n)
{
}

// From src/Resources/0x00A583F0_RIMTreeManager_SendRimLoaded.cpp
// FUNCTION: 0x00A583F0
void RIMTreeManager::SendRimLoaded(void *rimName)
{
    RimLoadedMessage msg(*static_cast<const ECBase::ECString *>(rimName));
    NotifyObservers(&msg);
}

// From src/Resources/0x00A58480_RIMTreeManager_SendRimUnloaded.cpp
// FUNCTION: 0x00A58480
void RIMTreeManager::SendRimUnloaded(const ECBase::ECString &rimName)
{
    RimUnloadedMessage msg(rimName);
    this->NotifyObservers(&msg);
}

// From src/Resources/0x00A58510_RIMTree_MakeRimFileName.cpp
// FUNCTION: 0x00A58510
ECBase::ECString RIMTree::MakeRimFileName(const ECBase::ECString &name)
{
    ECBase::ECString result(name);
    if (!result.empty())
    {
        result.append(L".rim");
    }
    return result;
}

// FUNCTION: 0x00A58590
ECBase::ECString RIMTree::GetRimPath(const ECBase::ECString &name)
{
    ECBase::ECString result;
    if (addinFolder.empty())
    {
        ECBase::ECString path = name + L".arl";
        if (ECResMan::Manager()->ResolveFilePath(&path))
        {
            unsigned pos = path.rfind(L".arl");
            if (pos != -1)
            {
                result = path.Left(pos) + L"\\";
                goto found;
            }
        }
        result = (L"ENV:" + name) + L"\\";
    found:;
    }
    else
    {
        result = addinFolder + FindAlias(L"ADDINS_ENV") + name + L"\\";
    }

    return result;
}

// From src/Resources/0x00A587E0_RIMTree_AreAllRimsLoaded.cpp
// FUNCTION: 0x00A587E0
bool RIMTree::AreAllRimsLoaded()
{
    bool result = true;
    ECBase::ECDynArray<ECBase::ECString> *names = &rimNames;
    unsigned count = names->size();
    for (unsigned i = 0; i < count; ++i)
    {
        ECBase::ECString out = MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
        if (ECResMan::Manager()->GetRimLoadState(&out) != 2)
        {
            result = false;
            break;
        }
    }
    return result;
}

// From src/Resources/0x00A588F0_RIMTree_Load.cpp
// FUNCTION: 0x00A588F0
bool RIMTree::Load()
{
    ECBase::ECDynArray<ECBase::ECString> *names = &rimNames;
    bool result = true;
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString name =
                MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
            int st = ECResMan::Manager()->GetRimLoadState(&name);
            if (st != 2 && st != 1)
            {
                ECBase::ECString path =
                    GetRimPath((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
                ECResMan::Manager()->AddSource(&path, true, 0x186a7, 0, 0, 0, 0);
                result = ECResMan::Manager()->LoadRim(&name, false, 0, 0, -1, -1, -1);
                if (!result)
                    break;
                manager->SendRimLoaded(const_cast<ECBase::ECString *>(
                    &(*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]));
            }
        } while (++i < count);
    }
    return result;
}

// From src/Resources/0x00A58B00_RIMTree_UpdateUnload.cpp
// FUNCTION: 0x00A58B00
bool RIMTree::UpdateUnload()
{
    bool result = true;
    ECBase::ECDynArray<ECBase::ECString> *names = &rimNames;
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString name =
                MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
            if (ECResMan::Manager()->IsRimRegistered(&name) == true)
            {
                int state = ECResMan::Manager()->GetRimLoadState(&name);
                if (state == 2 || state == 1)
                {
                    manager->SendRimUnloaded((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
                    ECResMan::Manager()->ReleaseRim(name);
                    result = false;
                }
                else if (state == 3)
                    result = false;
                else if (state == 0)
                {
                    ECBase::ECString path = GetRimPath(*static_cast<ECBase::ECString *>(names->At(i)));
                    ECResMan::Manager()->ReleaseSource(path);
                }
            }
            else
            {
                ECBase::ECString path =
                    GetRimPath((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
                ECResMan::Manager()->ReleaseSource(path);
            }
        } while (++i < count);
    }
    return result;
}

// FUNCTION: 0x00A58D40
bool RIMTree::HasNoChildren() const
{
    unsigned n = children.map.size();
    _ReadWriteBarrier();
    return n == 0;
}

// From src/Resources/0x00A58D50_RIMTreeManager_IsLoaded.cpp
// FUNCTION: 0x00A58D50
bool RIMTreeManager::IsLoaded(unsigned int treeId)
{
    bool found = loadedTrees.VectorContains(*reinterpret_cast<RIMTree *const *>(&treeId));
    return found ? true : false;
}

// From src/Resources/0x00A58D70_RIMTreeManager_IsLoading.cpp
// FUNCTION: 0x00A58D70
bool RIMTreeManager::IsLoading(unsigned int treeId)
{
    bool found = loadingTrees.VectorContains(*reinterpret_cast<RIMTree *const *>(&treeId));
    return found ? true : false;
}

// From src/Resources/0x00A58E30_RIMTree_FindNode.cpp
// FUNCTION: 0x00A58D90
template <> void WStringMap<RIMTree *>::ClearAndDeleteValues()
{
    for (Map::iterator it = map.begin(); it != map.end(); ++it)
    {
        delete it->second;
    }
    map.clear();
}

// FUNCTION: 0x00A58E30
RIMTree *RIMTree::FindNode(void *key)
{
    RIMTree *self = this;
    if (name.EqualsNoCase(*static_cast<ECBase::ECString *>(key)) == true && HasNoChildren() == true)
        return this;
    WStringMap<RIMTree *> &childMap = children;
    RIMTree *c = childMap.GetOrDefault(*static_cast<const ECBase::ECString *>(key));
    if (c != 0 && c->HasNoChildren() == true)
        return c;
    WStringMap<RIMTree *>::Iterator scan;
    if (childMap.map.size() != 0)
    {
        scan.it = childMap.map.begin();
        scan.valid = true;
        while (scan.valid)
        {
            RIMTree **value = scan.valid ? const_cast<RIMTree **>(&scan.it->second) : &self->children.defaultValue;
            RIMTree *child = *value;
            void *k = key;
            RIMTree *r = child->FindNode(k);
            if (r)
                return r;
            if (!scan.valid)
                return 0;
            ++scan.it;
            if (scan.it == childMap.map.end())
                break;
        }
    }
    return 0;
}

// FindNode calls empty() out of line (0x0086BEE0, folded with
// std::vector<void*>::empty).
template __declspec(noinline) bool std::vector<RIMTree *>::empty() const;

// From src/Resources/0x00A58F30_RIMTreeManager_FindNode.cpp
// FUNCTION: 0x00A58F30
RIMTree *RIMTreeManager::FindNode(void *name)
{
    RIMTree *found = rootTree->FindNode(name);
    if (!found)
    {
        ECBase::ECDynArray<RIMTree *> *children = &childTrees;
        if (!children->empty())
        {
            unsigned count = children->size();
            for (unsigned i = 0; i < count && !found; ++i)
            {
                found = (*static_cast<const ECBase::ECDynArray<RIMTree *> *>(children))[i]->FindNode(name);
            }
        }
    }
    return found;
}

// FUNCTION: 0x00A58FC0
void RIMTree::AppendChildren(ECBase::ECDynArray<RIMTree *> *outVector)
{
    WStringMap<RIMTree *>::Iterator scan;
    WStringMap<RIMTree *> &childMap = children;
    if (childMap.map.size() != 0)
    {
        scan.it = childMap.map.begin();
        scan.valid = true;
        while (scan.valid)
        {
            unsigned char valid = scan.valid;
            RIMTree **value = valid ? const_cast<RIMTree **>(&scan.it->second) : &children.defaultValue;
            outVector->push_back(*value);
            if (!valid)
                break;
            ++scan.it;
            if (scan.it == children.map.end())
                break;
        }
    }
}

// From src/Resources/0x00A590C0_RIMTreeManager_Update.cpp
// FUNCTION: 0x00A590C0
bool RIMTreeManager::Update(float seconds)
{
    unsigned i;
    for (i = 0; i < ((ECBase::ECDynArray<RIMTree *> &)unloadingTrees).size(); ++i)
    {
        RIMTree *tree = static_cast<const ECBase::ECDynArray<RIMTree *> &>(unloadingTrees)[i];
        if (tree && tree->UpdateUnload() == true)
        {
            unloadingTrees.RemoveValue(tree);
            --i;
        }
    }
    if (((ECBase::ECDynArray<RIMTree *> &)unloadingTrees).size())
    {
        double timer = unloadTimer;
        _ReadWriteBarrier();
        unloadTimer = (float)(timer + seconds);
        if (unloadTimer < 10.0f)
            return false;
        ((ECBase::ECDynArray<RIMTree *> &)unloadingTrees).Clear(false);
    }
    unloadTimer = 0.0f;
    for (i = 0; i < ((ECBase::ECDynArray<RIMTree *> &)queuedTrees).size(); ++i)
        if (static_cast<const ECBase::ECDynArray<RIMTree *> &>(queuedTrees)[i]->Load() == true)
            loadingTrees.push_back(static_cast<const ECBase::ECDynArray<RIMTree *> &>(queuedTrees)[i]);
    ((ECBase::ECDynArray<RIMTree *> &)queuedTrees).Clear(false);
    for (i = 0; i < ((ECBase::ECDynArray<RIMTree *> &)loadingTrees).size(); ++i)
    {
        if (static_cast<const ECBase::ECDynArray<RIMTree *> &>(loadingTrees)[i]->AreAllRimsLoaded())
        {
            loadedTrees.push_back(static_cast<const ECBase::ECDynArray<RIMTree *> &>(loadingTrees)[i]);
            ECBase::ECDynArray<ECBase::ECString> *names =
                static_cast<const ECBase::ECDynArray<RIMTree *> &>(loadingTrees)[i]->GetAddress_0x48();
            for (unsigned j = 0; j < names->size(); ++j)
            {
                if (ECResMan::Manager()->GetRimLoadState(&RIMTree::MakeRimFileName(
                        (*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[j])) != 2)
                    SendRimLoaded((void *)&(*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[j]);
            }
            loadingTrees.RemoveValue(static_cast<const ECBase::ECDynArray<RIMTree *> &>(loadingTrees)[i]);
            --i;
        }
    }
    if (i == 0)
        return true;
    return false;
}

// FUNCTION: 0x00A59490
RIMTree::RIMTree(RIMTreeManager *treeManager) : name(L""), children(0), rimNames(0), parent(0), manager(treeManager)
{
}

// From src/Resources/0x00A59520_RIMTree_RIMTree.cpp
// FUNCTION: 0x00A59520
RIMTree::~RIMTree()
{
    UpdateUnload();
    children.ClearAndDeleteValues();
}

// This method calls vector::size out of line, while AppendChildren inlines it.
#pragma inline_depth(0)

// From src/Resources/0x00A595B0_RIMTree_CollectDescendants.cpp
// FUNCTION: 0x00A595B0
void RIMTree::CollectDescendants(ECBase::ECDynArray<RIMTree *> *outVector)
{
    RIMTree *local = this;
    outVector->push_back(local);
    AppendChildren(outVector);
    unsigned int i = 0;
    if (outVector->size() > 0)
    {
        do
        {
            RIMTree **first = outVector->RawFirst();
            unsigned int n = first ? (unsigned int)(outVector->RawLast() - first) : 0;
            RIMTree **p;
            if (i < n)
            {
                _ReadWriteBarrier();
                p = first + i;
            }
            else
            {
                p = &ECBase::ECDynArray<RIMTree *>::s_default;
            }
            (*p)->AppendChildren(outVector);
            i = i + 1;
        } while (i < outVector->size());
    }
}

#pragma inline_depth(255)

// From src/Resources/0x00A59620_RIMTreeManager_Unload.cpp
// FUNCTION: 0x00A59620
bool RIMTreeManager::Unload(RIMTree *tree)
{
    if (tree != 0)
    {
        ECBase::ECDynArray<RIMTree *> descendants(0);
        if (IsLoaded((unsigned int)tree) || IsLoading((unsigned int)tree))
        {
            tree->CollectDescendants(&descendants);
            unsigned int count = descendants.size();
            for (unsigned int i = 0; i < count; ++i)
            {
                RIMTree **p = (RIMTree **)&static_cast<const ECBase::ECDynArray<RIMTree *> &>(descendants)[i];
                loadedTrees.RemoveValue(*p);
                RIMTree **q = (RIMTree **)&static_cast<const ECBase::ECDynArray<RIMTree *> &>(descendants)[i];
                (*q)->UpdateUnload();
                RIMTree **r = (RIMTree **)&static_cast<const ECBase::ECDynArray<RIMTree *> &>(descendants)[i];
                if (unloadingTrees.IndexOf(*r) == -1)
                {
                    unloadingTrees.push_back(*r);
                }
            }
            return true;
        }
    }
    return false;
}

// From src/Resources/0x00A59770_RIMTreeManager_RequestLoad.cpp
// FUNCTION: 0x00A59770
void RIMTreeManager::RequestLoad(RIMTree *tree)
{
    if (tree != 0)
    {
        ECBase::ECDynArray<RIMTree *> found(0);
        tree->CollectDescendants(&found);
        unsigned int count = found.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            if (!IsLoading((unsigned int)tree) && !IsLoaded((unsigned int)tree))
            {
                RIMTree **value = (RIMTree **)&static_cast<const ECBase::ECDynArray<RIMTree *> &>(found)[i];
                if (((Core::Vector *)&queuedTrees)->VectorIndexOf<unsigned int>((unsigned int *)value) == -1)
                {
                    queuedTrees.push_back(*value);
                }
            }
        }
    }
}

inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *out, void *valueRef)
{
    unsigned int local[2];
    Field *field = static_cast<Field *>(valueRef);
    ListPointer *list = static_cast<ListPointer *>(out);
    if (field != 0)
    {
        unsigned int offset = *reinterpret_cast<unsigned int *>(dataPtr + field->offset);
        if (offset != ~0u)
        {
            ImageHeader *header = *reinterpret_cast<ImageHeader **>(GetQword_0x0(local));
            char *data = reinterpret_cast<char *>(header) + header->dataBase;
            list->offset = offset;
            list->data = data;
            return out;
        }
    }
    list->data = 0;
    list->offset = ~0u;
    return out;
}

// The executable calls the out-of-line resize at 0x00616F20.
template __declspec(noinline) void std::vector<ECBase::ECString>::resize(unsigned int);

static __forceinline Gff4::ListReader ReadChildList(const Gff4::StructReader &reader, const Gff4::Field *field)
{
    if (field)
    {
        const int index = *reinterpret_cast<const int *>(reader.dataPtr + field->offset);
        if (index != -1)
        {
            Gff4::ListReader result;
            Gff4::ImageHeader *header = reader.image;
            unsigned int imageAddress = reinterpret_cast<unsigned int>(header);
            unsigned int size = reader.imageSize;
            result.elementType = static_cast<unsigned short>(field->typeWord);
            result.listAddress = imageAddress + header->dataBase + index;
            result.imageAddress = imageAddress;
            result.imageSize = size;
            return result;
        }
    }
    return Gff4::ListReader(0, 0, 0, 0xffffffffu);
}

static __forceinline void ReadRimChild(WStringMap<RIMTree *> &map, RIMTree *child, RIMTree *parent,
                                       Gff4::StructReader &element)
{
    RIMTree *value = child;
    child->ReadFromStruct(&element, parent, 0);
    if (!map.Insert(child->name, value))
        delete child;
}

// FUNCTION: 0x00A59860
template <> void ECBase::ECDynArray<RIMTree *>::DeleteAll(bool release)
{
    const size_t count = this->InlineSize();
    for (size_t i = 0; i < count; ++i)
    {
        RIMTree *member = this->CheckedAt(i);
        delete member;
    }
    if (release)
    {
        this->clear();
        std::vector<RIMTree *>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

// FUNCTION: 0x00A59980
void RIMTree::ReadFromStruct(Gff4::StructReader *reader, RIMTree *parentTree, const ECBase::ECString *folder)
{
    name = reader->ReadWStringById(0xcdd, ECBase::ECString());
    parent = parentTree;
    if (folder)
        addinFolder = *folder;

    Gff4::StructReader::ListPointer names;
    reader->MakeListReader(&names, reader->GetTemplateView().FindFieldById(0xcdb));
    if (names.data && names.offset != 0xffffffffu)
    {
        const unsigned int count = *reinterpret_cast<const unsigned int *>(names.data + names.offset);
        rimNames.resize(count);
        const int offset = names.offset;
        for (unsigned int i = 0; i < count; ++i)
            rimNames[i] =
                ECBase::ECString(static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(names.data, offset + (i + 1) * 4)));
    }

    Gff4::ListReader list = ReadChildList(*reader, reader->GetTemplateView().FindFieldById(0xcdc));
    if (list.first)
    {
        unsigned int count = *list.first;
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::StructReader element = list.GetStructElement(i);
            if (element.dataPtr)
            {
                ReadRimChild(children, new RIMTree(manager), this, element);
            }
        }
    }
}

// From src/Resources/0x00A59C50_RIMTreeManager_Clear.cpp
// FUNCTION: 0x00A59C50
void RIMTreeManager::Clear()
{
    if (rootTree != 0)
    {
        ((ECBase::ECDynArray<RIMTree *> &)loadedTrees).Clear(false);
        ((ECBase::ECDynArray<RIMTree *> &)loadingTrees).Clear(false);
        ((ECBase::ECDynArray<RIMTree *> &)queuedTrees).Clear(false);
        ((ECBase::ECDynArray<RIMTree *> &)unloadingTrees).Clear(false);
        RIMTree *t = rootTree;
        if (t != 0)
        {
            t->~RIMTree();
            ::operator delete(t);
        }
        rootTree = 0;
        ((ECBase::ECDynArray<RIMTree *> &)childTrees).DeleteAll(false);
    }
}

// From src/Resources/0x00A59CB0_RIMTreeManager_ReadTree.cpp
// FUNCTION: 0x00A59CB0
bool RIMTreeManager::ReadTree(Gff4::StructReader *reader, const ECBase::ECString *parentName)
{
    bool result = true;
    Gff4::StructReader field = reader->GetStructField(reader->GetTemplateView().FindFieldById(0xcda));
    if (!field.dataPtr)
        return false;

    if (rootTree && !parentName)
    {
        ECBase::ECString name = field.ReadWStringById(0xcdd, ECBase::ECString());
        RIMTree *loaded = rootTree;
        ECBase::ECString *loadedName = &loaded->name;
        if (name.EqualsNoCase(*loadedName) == true)
            result = false;
    }

    if (result == true)
    {
        if (rootTree && !parentName)
            Clear();

        RIMTree *tree = new RIMTree(this);
        RegisterTree(tree, parentName);
        tree->ReadFromStruct(&field, 0, parentName);
    }
    return result;
}
