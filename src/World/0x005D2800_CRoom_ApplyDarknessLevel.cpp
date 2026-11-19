// Candidate for 0x005D2800 CRoom::ApplyDarknessLevel. Check: python tools/daocheck.py <this file>

namespace std {
template <class T>
class vector {
public:
    vector(int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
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
    void ApplyDarknessLevel(float level);
    int pad0[0x364 / 4 - 1];   // +0x04 .. +0x363
    float darknessLevel;       // +0x364
};

// FUNCTION: 0x005D2800
void CRoom::ApplyDarknessLevel(float level)
{
    std::vector<void*> tmp(0);
    darknessLevel = level;
    bool eq = (level == 1.0f);
    Show(!eq);
}
