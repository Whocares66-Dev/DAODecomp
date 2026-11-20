extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
};
}

namespace std {
template<class T> struct vector {
    void* unk0;
    T* first;
    T* last;
    void* unk1;
    unsigned int size() const;
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    static T s_default;
    unsigned int Size() const { return this->first == 0 ? 0 : (unsigned int)(this->last - this->first); }
    T& at(unsigned int n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(this->first + n);
    }
    T& operator[](unsigned int i) {
        if (i < Size()) return at(i);
        return s_default;
    }
};
}

namespace std {
struct wstring {
    int pad[7];
};
}

namespace ECResMan {
class ResMan {
public:
    bool ReleaseRim(std::wstring* name);
};
ResMan* Manager();
}

class IRoomLayout {
public:
    virtual ~IRoomLayout() {}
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
    ECBase::ECDynArray<GraphicsStructures::Object*>* GetSceneObjectVector();
    void QueueFreeLevelMemory(int level);
    int pad0[0x264 / 4 - 1];   // +0x04 .. +0x263
    int loadState;             // +0x264
    int requestedState;        // +0x268
};

class CRoom : public IRoomLayout {
public:
    virtual ~CRoom() {}
    virtual void Unload(void* layout, int arg2);
    void DiscardPendingObjects(void* layout);
    void NoOp();
    int pad1[(0x2F8 - 0x26C) / 4];  // +0x26C .. +0x2F7
    std::wstring rimName;           // +0x2F8
};

// FUNCTION: 0x005D30E0
void CRoom::Unload(void* layout, int arg2)
{
    ECBase::ECDynArray<GraphicsStructures::Object*>* v = GetSceneObjectVector();
    for (unsigned int i = 0; i < v->size(); i++) {
        if ((*v)[i]) {
            delete (*v)[i];
            (*v)[i] = 0;
        }
    }
    loadState = 2;
    NoOp();
    ECResMan::Manager()->ReleaseRim(&rimName);
    DiscardPendingObjects(layout);
    QueueFreeLevelMemory(1);
    requestedState = 3;
}
