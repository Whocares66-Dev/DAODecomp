// Candidate for 0x005D2360 CRoom::Show.
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class Object {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void vf9C(bool b);
    virtual void vfA0(bool b);
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10C();
    virtual void vf110(float* darkness);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& Checked(unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T& operator[](unsigned int i)
    {
        if (i < Count())
            return Checked(i);
        return s_default;
    }
    static T s_default;
};
}

typedef ECBase::ECDynArray<GraphicsStructures::Object*> SceneObjectVector;

class Stub {
public:
    void NoOp();
};

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded() = 0;
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2) = 0;
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void Load(int index, void* layout, bool background) = 0;
    virtual void SetState() = 0;
    virtual void Unload(void* layout, int arg2) = 0;
    virtual int GetIndex() = 0;
    virtual void* GetModelPlacements() = 0;
    virtual unsigned int GetModelPlacementCount() = 0;
    virtual void* GetName();
    virtual float GetFogMaxDistance();
    virtual float GetFogMinDistance();
    virtual float GetFogMaxIntensity();
    virtual void vf40();
    virtual void SetFogMaxDistance(float value);
    virtual void SetFogMinDistance(float value);
    virtual void SetFogMaxIntensity(float value);
    virtual int GetState();
    virtual bool CanSeeRoom(int roomNumber) = 0;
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

    SceneObjectVector* GetSceneObjectVector();
};

class CRoom : public IRoomLayout {
public:
    virtual void Show(bool shown);

    int pad0[0x364 / 4 - 1];   // +0x04 .. +0x363
    float darknessLevel;       // +0x364
    unsigned char objectsPending;  // +0x368
    unsigned char pad1[3];
    float appliedDarkness;     // +0x36C
    bool shown;                // +0x370
};

// FUNCTION: 0x005D2360
void CRoom::Show(bool shown)
{
    SceneObjectVector& objects = *GetSceneObjectVector();
    unsigned int count = objects.Count();
    for (unsigned int i = 0; i < count; ++i) {
        if (objects[i] != 0) {
            objects[i]->vf110(&darknessLevel);
            if (shown)
                objects[i]->vf9C(true);
            else
                objects[i]->vfA0(true);
        }
    }
    ((Stub*)this)->NoOp();
    this->shown = shown;
}
