// Candidate for 0x005D2E60 CRoom::Update.

class RoomObject {
public:
    int pad0[6];
    void* field18;
};

struct Holder { RoomObject* p; };

namespace Multithreading {
class Event {
public:
    int unk0;
    bool Wait(unsigned int timeoutMs);
};
}

class Core {
public:
    int unk0;
    void GetVectorRange(void* outBegin, void* outEnd);
};

class CRoom {
public:
    virtual ~CRoom() {}
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2);
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void Load(int index, void* layout, bool background);
    virtual void SetState();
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
    void SetModelHandle(unsigned int index, void* value);
    void DeleteObjectTasks();
    void TakeInObjects(void* layout);
    int pad0[(0x2E0 - 4) / 4];       // +0x04 .. +0x2DF
    Multithreading::Event waitEvent; // +0x2E0
    Core vectorRange;                // +0x2E4
    int pad1[(0x324 - 0x2E8) / 4];   // +0x2E8 .. +0x323
    void** modelHandles;             // +0x324
    int pad2[(0x368 - 0x328) / 4];   // +0x328 .. +0x367
    unsigned char objectsPending;    // +0x368
};

// FUNCTION: 0x005D2E60
void CRoom::Update(float seconds, void* layout)
{
    if (objectsPending != 0 && waitEvent.Wait(0)) {
        int* b;
        int* e;
        vectorRange.GetVectorRange(&b, &e);
        int* it = *(int* volatile*)&b;
        int* last = *(int* volatile*)&e;
        unsigned int index = 0;
        for (; it < last; ++it) {
            if (*it != 0) {
                SetModelHandle(index, ((Holder volatile*)it)->p->field18);
            } else {
                SetModelHandle(index, 0);
            }
            ++index;
        }
        DeleteObjectTasks();
        modelHandles = 0;
        TakeInObjects(layout);
        objectsPending = 0;
    }
}
