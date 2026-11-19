#include <xmmintrin.h>

namespace Core {
class Core {
public:
    template <class T>
    int VectorIndexOf(T* value);
};
}

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template <class T>
struct vector : public Core::Core {
    int pad[4];
    vector(unsigned int count = 0);
    ~vector();
    void push_back(void* value);
};
}

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0) {}
    Vector4f(float a, float b, float c) : x(a), y(b), z(c) {}
};
}

class SoundEventInstance {
public:
    void Set3DPosition(void* position);
    void Set3DOrientation(void* forward);
    void Set3DVelocity(void* velocity);
};

class SoundManager {
public:
    static void* Get();
};

class SoundEmitter {
public:
    void AttachInstance(void* instance);
    std::wstring reverbPreset;
    unsigned char registered;
    unsigned char dirty;
    std::vector<int*> instances;
    Math::Vector4f position;
    Math::Vector4f direction;
    Math::Vector4f velocity;
};

// FUNCTION: 0x005B9520
void SoundEmitter::AttachInstance(void* instance)
{
    if (instance != 0) {
        SoundEventInstance* inst = (SoundEventInstance*)instance;
        if (instances.VectorIndexOf<unsigned int>((unsigned int*)&instance) == -1) {
            instances.push_back(&instance);
        }
        inst->Set3DPosition(&position);
        inst->Set3DOrientation(&direction);
        inst->Set3DVelocity(&velocity);
        void* mgr = SoundManager::Get();
        if (mgr != 0 && registered == 0) {
            instance = this;
            mgr = SoundManager::Get();
            std::vector<int*>* v = (std::vector<int*>*)((char*)mgr + 0xe4);
            if (v->VectorIndexOf<unsigned int>((unsigned int*)&instance) == -1) {
                v->push_back(&instance);
            }
            registered = 1;
        }
    }
}
