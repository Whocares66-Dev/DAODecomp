extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    class iterator {
    public:
        __forceinline iterator(T* p, const vector* v) : cont(v), ptr(p) {
            if (!(v->first <= p)) _invalid_parameter_noinfo();
        }
        const vector* cont;
        T* ptr;
    };
    int alval;
    T* first;
    T* last;
    T* end_;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline unsigned capacity() const { return first == 0 ? 0 : end_ - first; }
    __forceinline iterator end() { return iterator(last, this); }
    iterator insert(iterator where, const T& val);
    __forceinline void push_back(const T& val) {
        if (size() < capacity()) {
            T* p = last;
            *p = val;
            last = p + 1;
        } else {
            insert(end(), val);
        }
    }
};
}

namespace Physics {
class PhysicsActor;
class Joint {
public:
    virtual void vf00();
    virtual void GetActors(PhysicsActor** a, PhysicsActor** b);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int alval;
    T* first;
    T* last;
    T* end_;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    T& operator[](unsigned i) {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

namespace Physics {
class PhysicsActor {
public:
    virtual ~PhysicsActor();
    void GetJointsWithActor(PhysicsActor* actor, std::vector<Joint*>& out);
    int pad4[42];
    ECBase::ECDynArray<Joint*> joints;
};
}

// FUNCTION: 0x00820010
void Physics::PhysicsActor::GetJointsWithActor(PhysicsActor* actor, std::vector<Joint*>& out)
{
    for (unsigned i = 0; i < joints.size(); ++i) {
        PhysicsActor* a;
        PhysicsActor* b;
        joints[i]->GetActors(&a, &b);
        if (a == actor || b == actor) {
            Joint* joint = joints[i];
            out.push_back(joint);
        }
    }
}
