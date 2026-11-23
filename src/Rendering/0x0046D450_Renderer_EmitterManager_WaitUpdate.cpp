extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
class TaskGroup {
public:
    int pad[0xD];
    void Wait();
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    bool UnlockSplatBuffer();
};
void UnlockParticleVertexPools();
}

namespace Renderer {
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
};
}

namespace Renderer {
class EmitterManager {
public:
    static int s_updateEnabled;
    void WaitForUpdate();
private:
    int pad0[3];
    Multithreading::TaskGroup taskGroup;
    int pad1[5];
    vector<GraphicsStructures::ObjectNodeEmitter*> splatEmitters;
    bool lockSplatBuffers;
};
}

// FUNCTION: 0x0046D450
void Renderer::EmitterManager::WaitForUpdate()
{
    if (s_updateEnabled != 0) {
        taskGroup.Wait();
        if (lockSplatBuffers) {
            GraphicsStructures::UnlockParticleVertexPools();
            unsigned count = splatEmitters.size();
            for (unsigned i = 0; i < count; ++i) {
                splatEmitters[i]->UnlockSplatBuffer();
            }
        }
    }
}
