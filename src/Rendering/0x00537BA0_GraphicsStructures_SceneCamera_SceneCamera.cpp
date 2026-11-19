namespace std {
class wstring {
    int pad[7];
public:
    ~wstring();
};
}

namespace Graphics {
class ISceneInstance {
public:
    static void __cdecl Destroy(ISceneInstance* scene);
};

class ICamera {
public:
    virtual ~ICamera() {}
    virtual void SetPositionOrientation(float* position, float* rotation) = 0;
};
}

namespace GraphicsStructures {
class SceneCamera : public Graphics::ICamera {
public:
    virtual ~SceneCamera();
    virtual void SetPositionOrientation(float* position, float* rotation);
    Graphics::ICamera* innerCamera;
    std::wstring name;
    Graphics::ICamera* sceneCamera;
    Graphics::ISceneInstance* scene;
    unsigned char ownsScene;
};
}

// FUNCTION: 0x00537BA0
GraphicsStructures::SceneCamera::~SceneCamera()
{
    if (this->innerCamera != 0) {
        delete this->innerCamera;
    }
    if (this->ownsScene != 0) {
        if (this->sceneCamera != 0) {
            delete this->sceneCamera;
        }
        if (this->ownsScene != 0 && this->scene != 0) {
            Graphics::ISceneInstance::Destroy(this->scene);
        }
    }
}
