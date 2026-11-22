// Candidate for 0x005D2B80 CRoom::QueueObjectTasks. Check: python tools/daocheck.py <this file>

#include <windows.h>
#include "EC/ModelPlacementArray.h"  // verified class header (tools/adopt.py)
// Isolate the headers' private support declarations, as in ChunkTile.cpp.
#define std ThreadHeaderStd
#define ECDynArray ThreadHeaderDynArray
#define Task ThreadHeaderTask
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
#undef Task
#undef ECDynArray
#undef std
#define std ConstructHeaderStd
#include "GraphicsStructures/ConstructObjectTask.h"  // verified class header (tools/adopt.py)
#undef std

namespace Stub { void NoOp(int); int ReturnMaxInt(); }
namespace ECMemory { unsigned int __cdecl GetCurrentPoolId(); }
void* operator_new(unsigned int size);
void _invalid_parameter_noinfo();

namespace EC {

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void ReserveIfAboveSize(unsigned int n);
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    void** first;
    void** last;
    void** end;
    bool empty();
    void* insert(void* result, void* self, void* where, void* value);
};
}

__forceinline void QueueAndAppend(std::vector<void*>* vec, GraphicsStructures::ConstructObjectTask* task)
{
            void* value = task;
            ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask((Multithreading::ThreadHeaderTask*)task, 0);
            if ((vec->first == 0 ? 0 : (unsigned int)(vec->last - vec->first)) < (vec->first == 0 ? 0 : (unsigned int)(vec->end - vec->first))) {
                void** end = vec->last;
                *end = task;
                vec->last = end + 1;
            } else {
                void** where = vec->last;
                if (vec->first > where)
                    _invalid_parameter_noinfo();
                struct { void* container; void* position; } result;

                
                vec->insert(&result, vec, where, &value);
            }
}

class CRoom {
public:
    virtual ~CRoom() {}
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2);
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void Load(int index, void* layout, bool background);
    virtual void SetState(int state, void* chunks, int unused);
    virtual void Unload(void* layout, int arg2);
    virtual int GetIndex();
    virtual void* GetModelPlacements();
    virtual unsigned int GetModelPlacementCount();
    virtual void* GetName();
    virtual float GetFogMaxDistance();
    virtual float GetFogMinDistance();
    virtual float GetFogMaxIntensity();
    virtual void vf40();
    virtual void SetFogMaxDistance(float value);
    virtual void SetFogMinDistance(float value);
    virtual void SetFogMaxIntensity(float value);
    virtual int GetState();
    virtual bool CanSeeRoom(int roomNumber);
    virtual void SetSeen(int seen, bool immediate);
    virtual void UpdateDarkness(float seconds);
    virtual void Update(float seconds, void* layout);
    virtual void* GetCollisionTreeForest();
    virtual void* GetPlainTreeForest();
    virtual float GetDarknessLevel();
    virtual void SetFadeEnabled(bool lit);
    virtual bool IsLoadPending();
    virtual void CountModelUses(void* counts);
    virtual void Show(bool shown);

    void ResetPendingObjects();
    void QueueObjectTasks();

    int pad0[(0x264 - 4) / 4];
    int loadState;             // +0x264
    int requestedState;        // +0x268
    int pad1[(0x2E0 - 0x26C) / 4];
    int unk2E0;                // +0x2E0
    std::vector<void*> pendingVec;  // +0x2E4
    int pad2[(0x368 - 0x2F4) / 4];
    unsigned char objectsPending;   // +0x368
};

// FUNCTION: 0x005D2B80
void CRoom::QueueObjectTasks()
{
    loadState = 0;
    ResetPendingObjects();
    EC::ModelPlacementArray* placements = (EC::ModelPlacementArray*)GetModelPlacements();
    void* data = placements->Data();
    unsigned int n = placements->count;
    std::vector<void*>* vec = &pendingVec;
    ((ECBase::ECDynArray<unsigned char>*)vec)->ReserveIfAboveSize(n);
    Stub::NoOp(10);
    unsigned int i = 0;
    char* entry;
    if (n > 0) {
        entry = (char*)data + 0xb0;
        do {
            void* ev = 0;
            if (i == n - 1)
                ev = &unk2E0;
            GraphicsStructures::ConstructObjectTask* task = 0;
            task = new GraphicsStructures::ConstructObjectTask(ev, entry, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
            QueueAndAppend(vec, task);
            ++i;
            entry += 0x140;
        } while (i < n);
    }
    Stub::NoOp(10);
    if (!vec->empty())
        objectsPending = 1;
    else
        loadState = 1;
}




