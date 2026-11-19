// Candidate for 0x00A28B30 IRoomLayout::GetSceneObjectCount.

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2);
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    int pad0[0x2A8 / 4];
    void* sceneObjectsFirst;  // +0x2AC
    void* sceneObjectsLast;   // +0x2B0
};

// FUNCTION: 0x00A28B30
unsigned int IRoomLayout::GetSceneObjectCount()
{
    void* first = sceneObjectsFirst;
    if (first == 0) {
        return 0;
    }
    return ((int)sceneObjectsLast - (int)first) >> 2;
}
