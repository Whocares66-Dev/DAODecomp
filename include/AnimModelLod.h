#pragma once
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include <vector>
#include <string>

class AnimModel;
class Resources;
namespace GraphicsStructures
{
class Morph;
}
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/ConstructMorphMergeObjectTask.h"
namespace GraphicsStructures
{
class Mesh;
}

class AnimModelLod : public ECBase::ECDynArray<void *>
{
  public:
    // 0x54 bytes. The constructor 0x00A6D960 copies the name (ECString) to +0x0,
    // builds the arrays at +0x1C and +0x2C with ECDynArray(0) and the pointers at
    // +0x3C/+0x44 with SynchSafePointer(0), zeroes +0x4C and +0x50; PollResources
    // 0x00A6CB00 calls Resources::State on +0x1C's elements (4-byte stride) from
    // the cursor at +0x4C and sets +0x50.
    class Entry
    {
      public:
        Entry(const ECBase::ECString &name);
        ~Entry();
        bool PollResources();
        void RequestResources();
        ECBase::ECString name;
        ECBase::ECDynArray<Resources> resources;
        ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialObject> > ptrs;
        Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> ptrA;
        Multithreading::SynchSafePointer<GraphicsStructures::Mesh> ptrB;
        unsigned int nextResourceIndex;
        bool resourcesReady;
    };
    __forceinline void **At(unsigned i)
    {
        if (_Myfirst && i < size())
            return &operator[](i);
        return &s_defaultEntry;
    }
    __forceinline void Add(void *value)
    {
        push_back(value);
    }
    __forceinline bool TryPollResult(AnimModel *&result)
    {
        if (taskFinished == true)
        {
            if (!constructTask)
                return false;
            result = (AnimModel *)constructTask->constructedObject;
            delete constructTask;
            constructTask = 0;
        }
        else
        {
            result = 0;
        }
        return true;
    }
    bool Poll(AnimModel **);
    void DestroyEntries(bool);
    ~AnimModelLod();
    AnimModelLod(const ECBase::ECString &, int, int, int, const ECBase::ECString *); // 0x00A6DA00
    // 0x00A6DB20: the morph by value (AnimModelLods::RequestLodModel 0x00A68430
    // copies GraphicsStructures::Object::GetMorphSafePointer's through
    // SynchSafePointer<Morph>'s copy constructor 0x0054EB00)
    AnimModelLod(ECBase::ECDynArray<ECBase::ECString> *, Multithreading::SynchSafePointer<GraphicsStructures::Morph>,
                 bool, int, int, int, const ECBase::ECString *);
    static void *s_defaultEntry;
    GraphicsStructures::ConstructTask *constructTask;
    Multithreading::Event taskFinishedEvent;
    unsigned int flags;
    bool taskQueued;
    bool taskFinished;
};
