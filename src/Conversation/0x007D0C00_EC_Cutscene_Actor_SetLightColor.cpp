extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures {
class ILight {
public:
    virtual ~ILight();
    virtual void MarkPriority();
    virtual void GetPosition();
    virtual void GetName();
    virtual int vf10();
};

class ObjectNodePointLight {
public:
    void SetColor(const float* colour);
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetModelComponents();
    void SetLightColor(const float* rgba);
};
}
}

namespace std {
template<class T> class vector {
public:
    static T s_default;
    int pad0;
    T* first;
    T* last;

    __forceinline unsigned Size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& operator[](unsigned i) const {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T* At(unsigned i) const {
        if (i < Size()) return &(*this)[i];
        return &s_default;
    }
};
}

// FUNCTION: 0x007D0C00
void EC::Cutscene::Actor::SetLightColor(const float* rgba)
{
    std::vector<GraphicsStructures::ILight*>* c = (std::vector<GraphicsStructures::ILight*>*)GetModelComponents();
    if (c != 0) {
        unsigned n = c->Size();
        for (unsigned i = 0; i < n; ++i) {
            GraphicsStructures::ILight* p = *c->At(i);
            if (p->vf10() == 1)
                ((GraphicsStructures::ObjectNodePointLight*)((char*)p - 0x180))->SetColor(rgba);
        }
    }
}
