namespace Graphics {
class ISceneInstance {
public:
    void RemoveObject(void* objectInterface, int flag);
    void AddObject(void* objectInterface, int flag);
    void HandleObjectEvent(void* objectInterface, int event);
};
}

// FUNCTION: 0x0053A3D0
void Graphics::ISceneInstance::HandleObjectEvent(void* objectInterface, int event)
{
    switch (event) {
    case 1:
        RemoveObject(objectInterface, 0);
        return;
    case 2:
        AddObject(objectInterface, 1);
        return;
    }
}
