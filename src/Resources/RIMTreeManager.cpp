#include "RIMTreeManager.h"
#include "Gff4/StructReader.h"

#include "ECResMan/ResMan.h"
#include <stddef.h>

namespace ECMemory
{
}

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

// From src/Resources/0x005D8290_RIMTreeManager_RIMTreeManager.cpp
// FUNCTION: 0x005D8290
RIMTreeManager::~RIMTreeManager()
{
    Clear();
}

// Observable's constructor is inline in the exe (observers = 0); the base is
// copy-built from the cleared object
static const Messages::Observable &ClearObservers(Messages::Observable *self)
{
    self->observers = 0;
    return *self;
}
// From src/Resources/0x005DAEB0_RIMTreeManager_RIMTreeManager.cpp
// FUNCTION: 0x005DAEB0
RIMTreeManager::RIMTreeManager() : Messages::Observable(), rootTree(0), unloadTimer(0.0)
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

namespace
{
struct TreeName
{
    __declspec(align(4)) unsigned char storage[sizeof(ECBase::ECString)];
    TreeName(Gff4::StructReader &reader, unsigned int fieldId, const ECBase::ECString &fallback)
    {
        typedef void *(Gff4::StructReader::*ReadWStringInto)(void *, unsigned int, const ECBase::ECString &);
        ReadWStringInto fn = reinterpret_cast<ReadWStringInto>(
            static_cast<ECBase::ECString (Gff4::StructReader::*)(unsigned int, const ECBase::ECString &)>(
                &Gff4::StructReader::ReadWStringById));
        (reader.*fn)(storage, fieldId, fallback);
    }
    ~TreeName()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
    }
};
} // namespace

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
        TreeName name(field, 0xcdd, ECBase::ECString());
        RIMTree *loaded = rootTree;
        ECBase::ECString *loadedName = &loaded->name;
        if (reinterpret_cast<ECBase::ECString *>(&name)->EqualsNoCase(*loadedName) == true)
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

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void RimLoadedMessage::vf1C(int, int)
{
}

void RimUnloadedMessage::vf1C(int, int)
{
}

void RimLoadedMessage::vf20(int, int, int, int)
{
}

void RimUnloadedMessage::vf20(int, int, int, int)
{
}

void RimLoadedMessage::vf24(int, int)
{
}

void RimUnloadedMessage::vf24(int, int)
{
}

void RimLoadedMessage::vf28(int)
{
}

void RimUnloadedMessage::vf28(int)
{
}

// FUNCTION: 0x00A58300
ECBase::ECDynArray<ECBase::ECString> *RIMTree::GetAddress_0x48()
{
    return &rimNames;
}
