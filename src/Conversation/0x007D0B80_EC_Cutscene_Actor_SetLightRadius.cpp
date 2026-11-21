extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures {
class ILight {
public:
    virtual ~ILight();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10();
};

class ObjectNode { public: virtual ~ObjectNode(); int unk0[(0x180-4)/4]; };
class ObjectNodeLight : public ObjectNode, public ILight {};
class ObjectNodePointLight : public ObjectNodeLight {
public:
    void SetRadius(float radius);
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* begin;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { if (!begin) return 0; return (unsigned)(end-begin); }
    __forceinline T* data() { return begin; }
    __forceinline T& Checked(unsigned i) const { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
    __forceinline T& operator[](unsigned i) const { if (i < size()) return Checked(i); return s_default; }
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetLightRadius(float radius);
    std::vector<GraphicsStructures::ILight*>* GetModelComponents();
};
}
}

// FUNCTION: 0x007D0B80
void EC::Cutscene::Actor::SetLightRadius(float radius)
{
    std::vector<GraphicsStructures::ILight*>* c = GetModelComponents();
    if (c) {
        int i;
        unsigned count = c->begin == 0 ? 0 : (unsigned)(c->end - c->begin);
        for (i = 0; (unsigned)i < count; ++i) {
            GraphicsStructures::ILight* p = (*c)[i];
            if (p->vf10() == 1)
                static_cast<GraphicsStructures::ObjectNodePointLight*>(p)->SetRadius(radius);
        }
    }
}
