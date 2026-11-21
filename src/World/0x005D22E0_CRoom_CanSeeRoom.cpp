namespace EC { class ChunkManager; }

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& checked(unsigned int index)
    {
        if (index >= size())
            _invalid_parameter_noinfo();
        return first[index];
    }

    __forceinline T& operator[](unsigned int index)
    {
        if (index < size())
            return checked(index);
        return s_default;
    }
};
}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded() = 0;
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2) = 0;
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void Load(int index, void* layout, bool background) = 0;
    virtual void SetState(int state, EC::ChunkManager* chunks, int unused) = 0;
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
protected:
    char pad4[0x14 - 4];
    int roomId;
    char pad18[0xb0 - 0x18];
    ECBase::ECDynArray<unsigned int> visibilityList;
};

class CRoom : public IRoomLayout {
public:
    virtual bool CanSeeRoom(int roomNumber);
};

// FUNCTION: 0x005D22E0
bool CRoom::CanSeeRoom(int roomNumber)
{
    bool found = false;
    if (roomNumber == roomId) {
        found = true;
    } else {
        for (int i = 0; i < static_cast<int>(visibilityList.size()); ++i) {
            if (visibilityList[i] == static_cast<unsigned int>(roomNumber)) {
                found = true;
                break;
            }
        }
    }
    return found;
}
