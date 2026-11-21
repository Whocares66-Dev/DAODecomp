void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    int pad[7];
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    class iterator {
    public:
        vector* owner;
        T* ptr;
        __forceinline iterator(T* p, vector* v) {
            if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
            owner=v; ptr=p;
        }
        __forceinline T& operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline iterator& operator+=(int n) {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr+n <= owner->last && ptr+n >= owner->first)) _invalid_parameter_noinfo();
            ptr+=n; return *this;
        }
        __forceinline iterator operator-(int n) const { iterator t=*this; t+=-n; return t; }
    };
    __forceinline iterator begin() { return iterator(first,this); }
    __forceinline iterator finish() { return iterator(last,this); }
    __forceinline unsigned int count() { unsigned int n=0; if (first) n=unsigned(last-first); return n; }
    __forceinline void Begin(T*& p) { if (count()) p = &*begin(); else p = 0; }
    __forceinline T* End() { return count() ? &*(finish()-1)+1 : 0; }
    __forceinline T& operator[](unsigned i) { if (i<count()) { T*& p=first; return p[i]; } return s_default; }
    unsigned int size();
    void push_back(const T& value);
    static T s_default;
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Physics {
class ShapePrototype {
public:
    int pad0[2];
    std::wstring name;
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    char pad0[0x11c];
    struct PhysicsDescription* physicsDescription;
};

class ObjectNode {
public:
    char pad0[0x174];
    ObjectNodeBlueprint* blueprint;
};

struct PhysicsDescription {
    int pad0;
    std::vector<unsigned int> shapes;
};


class Object {
public:
    unsigned int GetPhysicsDescriptionNames(void* outNames);
    bool HasPhysicsNodes();
private:
    char pad0[0xA4];
    std::vector<ObjectNode*> physicsNodes;
};
}

// FUNCTION: 0x0054DB60
unsigned int GraphicsStructures::Object::GetPhysicsDescriptionNames(void* outNames)
{
    std::vector<std::wstring>* out = (std::vector<std::wstring>*)outNames;
    ((Object*)((char*)this - 0xC))->HasPhysicsNodes();
    std::vector<ObjectNode*>* vec = &physicsNodes;
    ObjectNode** cur; vec->Begin(cur);
    for (;;) {
        ObjectNode** endp = vec->End();
        if (cur == endp) break;
        std::vector<unsigned int>* shapes = &(*cur)->blueprint->physicsDescription->shapes;
        for (unsigned int i = 0; i < shapes->size(); ++i) {
            out->push_back((*(std::vector<Physics::ShapePrototype*>*)shapes)[i]->name);
        }
        cur = cur + 1;
    }
    if (!out->first) return 0;
    return (unsigned int)((int)((char*)out->last - (char*)out->first) / 0x1c);
}
