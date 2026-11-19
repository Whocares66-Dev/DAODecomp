namespace std {
template<class T> struct vector {
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
};
}

namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    virtual void vf4();
    virtual void vf8();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(void* context);
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter;

class ObjectNodeEmitterGroup {
public:
    void Render(void* context);
    char pad0[0xc4];
    std::vector<ObjectNodeEmitter*> emitterList;
};
}

// FUNCTION: 0x0053D520
void GraphicsStructures::ObjectNodeEmitterGroup::Render(void* context)
{
    unsigned count;
    if (emitterList.first == 0)
        count = 0;
    else
        count = emitterList.last - emitterList.first;
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter** p;
        if (i < emitterList.size())
            p = emitterList.first + i;
        else
            p = &std::vector<ObjectNodeEmitter*>::s_default;
        ObjectNodeEmitter* e = *p;
        ((Graphics::IRenderableNode*)((char*)e + 0x180))->vf14(context);
    }
}
