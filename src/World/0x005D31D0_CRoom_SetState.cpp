// Candidate for 0x005D31D0 CRoom::SetState.

namespace EC {
class ChunkManager {
public:
    void RemovePendingRoom(void* room);
    void AddPendingRoom(void* room);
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
    virtual void SetState(int state, EC::ChunkManager* chunks, int unused);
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
    void DiscardPendingObjects(void* layout);
    int pad0[(0x264 - 4) / 4];
    int loadState;             // +0x264
    int requestedState;        // +0x268
    char pad1[0x371 - 0x26C];
    unsigned char loadingInBackground;  // +0x371
};

// FUNCTION: 0x005D31D0
void CRoom::SetState(int state, EC::ChunkManager* chunks, int unused)
{
    if (state != 1 && !loadingInBackground) {
        if (GetState() != state) {
            requestedState = state;
            switch (state) {
            case 3:
                if (loadState == 2) {
                    DiscardPendingObjects(chunks);
                    return;
                }
                if (loadState == 1) {
                    Unload(chunks, 0);
                }
                if (loadState == 0) {
                    DiscardPendingObjects(chunks);
                }
                loadState = 1;
                chunks->RemovePendingRoom(this);
                Unload(chunks, 0);
                return;
            case 4:
                if (loadState != 1 && loadState != 0) {
                    Load(1, chunks, true);
                    return;
                }
                chunks->RemovePendingRoom(this);
                return;
            case 5:
                if (loadState != 1) {
                    if (loadState == 0) {
                        chunks->AddPendingRoom(this);
                        return;
                    }
                    Load(1, chunks, false);
                    return;
                }
                break;
            }
        }
    }
}
