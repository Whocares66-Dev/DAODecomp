void _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    bool empty();
    __forceinline T* begin() {
        T* p = first;
        if (p != 0) {
            if (size() != 0) {
                if (p > last)
                    _invalid_parameter_noinfo();
                if (p >= last)
                    _invalid_parameter_noinfo();
                return p;
            }
        }
        return 0;
    }
    __forceinline unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline T* end() {
        T* f = first;
        if (f != 0) {
            T* l = last;
            if (size() != 0) {
                if (f > l)
                    _invalid_parameter_noinfo();
                struct { T* volatile a; T* volatile b; } sv;
                T* old = l;
                sv.b = old;
                if (old - 1 > last || old - 1 < first)
                    _invalid_parameter_noinfo();
                T* p = l - 1;
                if (p >= last)
                    _invalid_parameter_noinfo();
                return p + 1;
            }
        }
        return 0;
    }
};
}

namespace Physics {

class PhysicsActor {
public:
    virtual void vf0();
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
    virtual void vf34();
    virtual void vf38();
    virtual bool vf3C();
    void SetGlobalPosition(float* pos);
};

class PhysicsObject {
public:
    virtual void vf0();
    int unk4;
    std::vector<void*> items;
    void SetPosition(float* pos);
};

}

// FUNCTION: 0x008393B0
void Physics::PhysicsObject::SetPosition(float* pos)
{
    if (!items.empty()) {
        void** it = items.begin();
        while (it != items.end()) {
            if (!((Physics::PhysicsActor*)*it)->vf3C())
                ((Physics::PhysicsActor*)*it)->SetGlobalPosition(pos);
            it = it + 1;
        }
    }
}
