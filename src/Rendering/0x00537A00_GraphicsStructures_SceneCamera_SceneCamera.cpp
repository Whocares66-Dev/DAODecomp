namespace std {
class wstring {
    int pad[7];
public:
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* b) const;
};
}

class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    static Vector3& Zero() {
        static Vector3 s_vector;
        return s_vector;
    }
};

namespace Math { struct Vector4f { float x,y,z,w; __forceinline Vector4f(const Vector3& v) : x(v.x), y(v.y), z(v.z) {} }; }

namespace Renderer {
class PerspectiveCamera {
    int pad[0x150 / 4];
public:
    PerspectiveCamera(const std::wstring& name, bool applyAspectCorrection, int queueType);
};
class OrthogonalCamera {
    int pad[0x150 / 4];
public:
    OrthogonalCamera(const std::wstring& name, int queueType);
};
}

namespace Graphics {
class ICamera {
public:
    virtual ~ICamera() {}
    virtual void SetPositionOrientation(float* position, float* rotation) = 0;
};
}

namespace GraphicsStructures {
class SceneCamera : public Graphics::ICamera {
public:
    SceneCamera(const std::wstring* name, bool applyAspectCorrection, int orthogonal);
    virtual ~SceneCamera();
    virtual void SetPositionOrientation(float* position, float* rotation);
    Graphics::ICamera* innerCamera;
    std::wstring name;
    Graphics::ICamera* sceneCamera;
    void* scene;
    bool ownsScene;
    Math::Vector4f vec120;
};
}

// FUNCTION: 0x00537A00
GraphicsStructures::SceneCamera::SceneCamera(const std::wstring* n, bool applyAspectCorrection, int orthogonal)
    : name(*n), vec120(Vector3::Zero())
{
    ownsScene = false;
    scene = 0;
    sceneCamera = 0;
    switch (orthogonal) {
    case 1:
        innerCamera = (Graphics::ICamera*)new Renderer::OrthogonalCamera(n->operator+(L"_3d"), 1);
        break;
    default:
        innerCamera = (Graphics::ICamera*)new Renderer::PerspectiveCamera(n->operator+(L"_3d"), applyAspectCorrection, 1);
        break;
    }
}
