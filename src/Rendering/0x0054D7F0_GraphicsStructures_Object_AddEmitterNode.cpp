#include <intrin.h>
namespace std {
template<class T> class vector {
public:
    void push_back(const T&);
    int pad[4];
};
}
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
    int pad[4];
};
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {};
}
namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual int GetKind();
};
class ObjectNodeEmitter;
class Object {
public:
    void AddEmitterNode(ObjectNode* volatile node);
    int pad0[0xA0/4];
    ECBase::ECDynArray<ObjectNodeEmitter*> emitters;
};
}
// FUNCTION: 0x0054D7F0
void GraphicsStructures::Object::AddEmitterNode(ObjectNode* volatile node)
{
    ObjectNode* n = node;
    if (n->GetKind() != 6 && n->GetKind() != 7 &&
        n->GetKind() != 0x13 && n->GetKind() != 0x14)
        return;
    if (((Core*)&emitters)->VectorIndexOf((unsigned int*)&node) == -1)
        ((std::vector<unsigned int>*)&emitters)->push_back((unsigned int&)node);
}
