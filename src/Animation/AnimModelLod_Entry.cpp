#include "Resources.h"
#include "AnimModelLod.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Graphics/MaterialObjectManager.h"
#include "Gff4/StructReader.h"

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF0468;

template <> bool std::vector<Resources>::empty() const;

template <> void std::vector<Resources>::push_back(const Resources &value);

template __declspec(noinline)
void std::vector<Multithreading::SynchSafePointer<int> >::push_back(const Multithreading::SynchSafePointer<int> &value);

// From src/Animation/0x00A6CB00_AnimModelLod_Entry_PollResources.cpp
// FUNCTION: 0x00A6CB00
bool AnimModelLod::Entry::PollResources()
{
    if (!resourcesReady)
    {
        unsigned count = resources.size();
        while (nextResourceIndex < count)
        {
            if (resources.GetOrDefault(nextResourceIndex)->State() == 1)
                return false;
            ++nextResourceIndex;
        }
        resourcesReady = true;
    }
    return resourcesReady;
}

// From src/Animation/0x00A6CC60_AnimModelLod_Entry_Entry.cpp
// FUNCTION: 0x00A6CC60
AnimModelLod::Entry::~Entry()
{
}

// FUNCTION: 0x00A6D5A0
void AnimModelLod::Entry::RequestResources()
{
    static ECBase::ECString s_fileName;
    static ECBase::ECString s_extension;
    static ECBase::ECString s_maoExtension(L"mao");
    static ECBase::ECString s_mshExtension(L"msh");
    static ECBase::ECString s_mmhExtension(L".mmh");

    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    ptrA = reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(mgr->FindObjectBlueprint(&name));
    if (ptrA.target == 0)
    {
        DependencyEntry found = mgr->dependencies.FindNoCase(name + s_mmhExtension);
        if (found.data != 0 && found.offset != 0xFFFFFFFF)
        {
            unsigned int count = *(const unsigned int *)(found.data + found.offset);
            for (unsigned int i = 0; i < count; ++i)
            {
                const wchar_t *s = (const wchar_t *)Gff4::ReadStringPtrAt((void *)found.data, found.offset + 4 + i * 4);
                s_fileName.Assign(s);
                unsigned int dot = s_fileName.find(L'.', 0);
                if (dot != (unsigned int)-1)
                {
                    s_extension = s_fileName.CheckedSubstring(dot + 1, (unsigned int)-1);
                    if (s_extension == s_maoExtension)
                    {
                        Graphics::MaterialObjectManager::Handle h =
                            Graphics::MaterialObjectManager::Get()->Find(&s_fileName);
                        if (h.target != 0)
                        {
                            ptrs.push_back(reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(h));
                            continue;
                        }
                    }
                    else if (s_extension == s_mshExtension)
                    {
                        ptrB =
                            reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(mgr->FindMesh(&s_fileName));
                        if (ptrB.target != 0)
                        {
                            continue;
                        }
                    }
                }
                Resources res;
                res = Resources::FindNoWait(&s_fileName, DAT_00AF0468);
                if (res.resource != 0)
                {
                    res.State();
                    resources.push_back(res);
                }
            }
        }
    }
    resourcesReady = resources.empty();
}

// From src/Animation/0x00A6D960_AnimModelLod_Entry_Entry.cpp
// FUNCTION: 0x00A6D960
AnimModelLod::Entry::Entry(const ECBase::ECString &name) : name(name), resources(0), ptrs(0), ptrA(0), ptrB(0)
{
    nextResourceIndex = 0;
    resourcesReady = false;
    RequestResources();
}
