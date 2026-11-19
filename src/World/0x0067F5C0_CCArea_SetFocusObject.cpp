namespace Graphics {
class ISceneInstance {
public:
    void SetFocusObject(unsigned int object);
};
}

class CCArea {
public:
    char pad0[0x62C];
    Graphics::ISceneInstance* scene;
    void SelectFrameBufferEffects(void* source);
    void SetFocusObject(void* object);
};

// FUNCTION: 0x0067F5C0
void CCArea::SetFocusObject(void* object)
{
    if (scene != 0) {
        scene->SetFocusObject((unsigned int)object);
        SelectFrameBufferEffects(object);
    }
}
