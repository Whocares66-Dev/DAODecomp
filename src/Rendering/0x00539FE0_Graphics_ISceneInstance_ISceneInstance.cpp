namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace Vector3 {
struct Vector3f {
    float x, y, z;
};
class Zero {
public:
    static unsigned int s_guard;
    static Vector3f s_vector;
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void resize(unsigned int newSize);
    ~vector();
    int pad[4];
};
}
namespace Core {
template<class T> class ListQueue {
public:
    ListQueue(unsigned int unused);
    ~ListQueue();
    int pad[4];
};
}

namespace Renderer {
class EclipseUmbraScene {
public:
    EclipseUmbraScene(void* scene);
    int pad[0x20];
};
}

class AtmosphereConstants {
public:
    AtmosphereConstants(void* owner);
    int pad[0x60];
};

class AtmosphereSky {
public:
    void SetDefaults(int preset);
};

namespace Graphics {
class ISceneSubManager {
public:
    static ISceneSubManager* Create(int kind, void* scene);
};

unsigned __int64 ParseMaterialCategories(const wchar_t* name);

class ISceneInstance {
public:
    ISceneInstance(bool deferring);
    virtual void OnObjectAdded();
    virtual void OnObjectRemoved();
    virtual void HandleObjectEvent();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetSubmissionQueue(int which);

    struct PlayerPosition {
        float x, y, z, w;
        PlayerPosition() {
            if ((Vector3::Zero::s_guard & 1) == 0) {
                Vector3::Zero::s_guard = Vector3::Zero::s_guard | 1;
                Vector3::Zero::s_vector.x = 0.0f;
                Vector3::Zero::s_vector.y = 0.0f;
                Vector3::Zero::s_vector.z = 0.0f;
            }
            x = Vector3::Zero::s_vector.x;
            y = Vector3::Zero::s_vector.y;
            z = Vector3::Zero::s_vector.z;
        }
    };

    int pad0[3];
    unsigned char drawEnabled;
    unsigned char drawOnce;
    unsigned char pad1[2];
    std::vector<Math::Vector4f> fogParameters;
    int waterFogParameters;
    int pad2[3];
    std::vector<Math::Vector4f> skyParameters;
    std::vector<Math::Vector4f> cloudParameters;
    std::vector<unsigned int> field54;
    void* layout;
    void* focusObject;
    int pad3[1];
    PlayerPosition playerPosition;
    void* speedTreeWorld;
    void* offscreenTarget;
    void* atmosphere;
    unsigned char unk8C;
    char pad4[3];
    Core::ListQueue<void*> objects;
    std::vector<unsigned int> field_0xA0;
    std::vector<unsigned int> updateObjects;
    void* camera;
    unsigned char ownsCamera;
    char pad5[3];
    void* physicsManager;
    void* physicsScene;
    unsigned char simple;
    char pad6[3];
    void* umbraScene;
    void* animManager;
    void* lightManager;
    void* emitterManager;
    std::vector<unsigned int> pendingObjects;
    char pad7[0xc];

    static unsigned __int64 s_backgroundCategories;
    static unsigned __int64 s_terrainCategory;
};
}

// FUNCTION: 0x00539FE0
Graphics::ISceneInstance::ISceneInstance(bool deferring)
    : drawEnabled(1), drawOnce(0), fogParameters(0),
      skyParameters(0), cloudParameters(0), field54(0), layout(0), focusObject(0),
      playerPosition(), speedTreeWorld(0), offscreenTarget(0), unk8C(0), objects(0),
      field_0xA0(0), updateObjects(0), camera(0), physicsManager(0), physicsScene(0),
      simple(0), umbraScene(0), animManager(0), lightManager(0), emitterManager(0),
      pendingObjects(0)
{
    fogParameters.resize(2);
    skyParameters.resize(9);
    cloudParameters.resize(3);
    simple = deferring;
    if (!deferring) {
        umbraScene = new Renderer::EclipseUmbraScene(this);
        animManager = Graphics::ISceneSubManager::Create(0, this);
        lightManager = Graphics::ISceneSubManager::Create(1, this);
        emitterManager = Graphics::ISceneSubManager::Create(2, this);
    }
    atmosphere = new AtmosphereConstants(this);
    ((AtmosphereSky*)atmosphere)->SetDefaults(2);
    s_backgroundCategories = ParseMaterialCategories(L"vista") | ParseMaterialCategories(L"static3") | ParseMaterialCategories(L"sky") | ParseMaterialCategories(L"terrain");
    s_terrainCategory = ParseMaterialCategories(L"terrain");
}
