namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};

class wstring {
public:
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace Multithreading {
class Event {
public:
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
    int handle;
};
}

namespace EC {
class ModelPlacementArray {
public:
    ModelPlacementArray(int count);
    ~ModelPlacementArray();
    int pad[3];
};
}

class IRoomLayout {
public:
    IRoomLayout();
    virtual ~IRoomLayout();
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void*, void*);
    virtual void* GetSceneObject(unsigned int);
    virtual unsigned int GetSceneObjectCount();
};

class CRoom : public IRoomLayout {
public:
    CRoom(int index, int roomNumber);
    virtual ~CRoom();
    virtual bool IsLoaded();
    virtual bool LoadRml(void* arg1, void* arg2);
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
    virtual void SetSeen(int state, int immediate);
    virtual void UpdateDarkness(float seconds);
    virtual void Update(float seconds, void* layout);
    virtual void* GetCollisionTreeForest();
    virtual void* GetPlainTreeForest();
    virtual float GetDarknessLevel();
    virtual void SetFadeEnabled(bool lit);
    virtual bool IsLoadPending();
    virtual void CountModelUses(void* counts);
    virtual void Show(bool shown);

    int pad0[4];                       // +0x04
    int roomId;                        // +0x14
    int pad1[(0x100 - 0x18) / 4];
    int seenState;                     // +0x100
    int pad2[(0x264 - 0x104) / 4];
    int loadState;                     // +0x264
    int requestedState;                // +0x268
    int pad3[(0x2E0 - 0x26C) / 4];
    Multithreading::Event unk2E0;      // +0x2E0
    std::vector<void*> unk2E4;         // +0x2E4
    unsigned char fadeEnabled;         // +0x2F4
    unsigned char pad2F5[3];
    std::wstring rimName;              // +0x2F8
    int unk314;                        // +0x314
    float unk318;                      // +0x318
    int pad31C;
    int index;                         // +0x320
    void** modelHandles;               // +0x324
    struct DarknessFade {
        float start, target, duration, current, saved, elapsed, fraction;
        unsigned char active;
        DarknessFade() { fraction = 0.0f; elapsed = 0.0f; duration = 0.0f; saved = 0.0f; active = 0; }
        __forceinline void Reset() { start = 1.0f; target = 1.0f; active = 0; duration = 0.0f; elapsed = 0.0f; current = 1.0f; }
    } darknessFade;
    std::vector<unsigned int> pendingObjects;  // +0x348
    EC::ModelPlacementArray modelPlacements;   // +0x358
    float darknessLevel;               // +0x364
    unsigned char objectsPending;      // +0x368
    unsigned char pad369[3];
    float appliedDarkness;             // +0x36C
    unsigned char shown;               // +0x370
    unsigned char loadingInBackground; // +0x371
};

// FUNCTION: 0x005D35C0
CRoom::CRoom(int index, int roomNumber)
    : unk2E0(0, 0), unk2E4(0), rimName(), unk318(1.0f), unk314(0), index(index),
      pendingObjects(0), modelPlacements(0)
{
    appliedDarkness = -1.0f;
    roomId = roomNumber;
    objectsPending = 0;
    shown = 1;
    loadingInBackground = 0;
    darknessFade.Reset();
    seenState = 0;
    loadState = 2;
    darknessLevel = 0.0f;
    requestedState = 3;
    modelHandles = 0;
    fadeEnabled = 1;
    std::wstring name("");
    rimName = name;
}
