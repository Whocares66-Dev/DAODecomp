namespace Math {
class Matrix4x4f {
public:
    static Matrix4x4f* GetIdentity();
};
}

void _invalid_parameter_noinfo();

namespace Core {
template<class T> class ListQueue;
}

namespace std {
template<class T> class list {
public:
    int pad0[4];
    list(int unused);
    ~list() throw();
    void push_back(const void* value);
};
}

namespace Core {
template<class T> class ListQueue : public std::list<T> {
public:
    ListQueue(int unused);
    unsigned int PopFront();
};
}

class ResourceHandle {
public:
    ResourceHandle& operator=(const ResourceHandle& p);
    void* target;
    void* Get() const;
};

namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    bool operator==(const SynchSafePointer& other) const;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    struct Iter {
        const ECDynArray* c;
        T* ptr;
        __forceinline Iter(T* p, const ECDynArray* owner) {
            if (!(owner && owner->first <= p && p <= owner->last)) _invalid_parameter_noinfo();
            c = owner; ptr = p;
        }
        __forceinline Iter operator-(int n) const {
            Iter tmp = *this;
            if (!tmp.c) _invalid_parameter_noinfo();
            if (!(tmp.ptr - n <= tmp.c->last && tmp.ptr - n >= tmp.c->first)) _invalid_parameter_noinfo();
            tmp.ptr -= n;
            return tmp;
        }
        __forceinline T& operator*() const {
            if (!c) _invalid_parameter_noinfo();
            if (!(ptr < c->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    __forceinline T* begin() {
        T* f = first;
        if (f && size()) {
            Iter it(f, this);
            return &*it;
        }
        return 0;
    }
    __forceinline T* end() {
        T* f = first;
        if (f) {
            T* l = last;
            if (size()) {
                Iter it(l, this);
                return &*(it - 1) + 1;
            }
        }
        return 0;
    }
};
}

namespace GraphicsStructures {
class ObjectNode;

class ObjectNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void UpdateBindPose(Math::Matrix4x4f* m);
    virtual bool ApplyMorph(void* morph, int arg, int mode);
    int pad0[3];
    ECBase::ECDynArray<ObjectNode*> children;
};

class Object {
public:
    bool SetMorph(const Multithreading::SynchSafePointer<int>* morphPointer, int unused);
private:
    char pad0[0x50];
    ObjectNode* rootNode;
    char pad1[0xe4 - 0x54];
    bool placeChanged;
    bool transformsPending;
    char pad2[0x274 - 0xe6];
    Multithreading::SynchSafePointer<int> morphRef;
};
}

// FUNCTION: 0x0054EB20
bool GraphicsStructures::Object::SetMorph(const Multithreading::SynchSafePointer<int>* morphPointer, int unused)
{
    bool result = true;
    if (morphPointer->target == 0) {
        return result;
    }
    if (morphRef.target != 0) {
        return morphRef == *morphPointer;
    }
    morphRef.ResourceHandle::operator=(*morphPointer);
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<void*> pending(0);
    ObjectNode* node = rootNode;
    while (node != 0) {
        const ResourceHandle* s = (const ResourceHandle*)morphPointer;
        result = result & node->ApplyMorph((void*)s->Get(), unused, 0);
        ECBase::ECDynArray<ObjectNode*>& children = node->children;
        for (ObjectNode** cur = children.begin(); cur != children.end(); ++cur) {
            pending.push_back(cur);
        }
        node = reinterpret_cast<ObjectNode*>(pending.PopFront());
    }
    rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    return result;
}

