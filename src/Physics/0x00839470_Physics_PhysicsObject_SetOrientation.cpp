void __cdecl _invalid_parameter_noinfo();

namespace std {
template <class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    bool empty();
    T* begin() {
        T* f = first;
        if ((f == 0 ? 0 : (int)(last - f)) != 0) {
            if (f > last)
                _invalid_parameter_noinfo();
            if (f >= last)
                _invalid_parameter_noinfo();
            return f;
        }
        return 0;
    }
    T* end(T* volatile& saved) {
        T* f = first;
        if ((f == 0 ? 0 : (int)(last - f)) != 0) {
            T* l = last;
            if (f > l)
                _invalid_parameter_noinfo();
            saved = l;
            if (l - 1 > last || l - 1 < first) _invalid_parameter_noinfo();
            T* p = l - 1;
            if (p >= last) _invalid_parameter_noinfo();
            return p + 1;
        }
        return 0;
    }
};
}

class Quaternion {
public:
    float x, y, z, w;
    Quaternion* Conjugate(Quaternion* __restrict out);
    void Normalize();
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
};

namespace Physics {

class PhysicsActor {
public:
    virtual void vf00();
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
    void SetGlobalOrientation(Quaternion* q);
};

class PhysicsObject {
public:
    char pad0[8];
    std::vector<PhysicsActor*> actors;
    void SetOrientation(Quaternion* q, Quaternion* other);
};

}

// FUNCTION: 0x00839470
void Physics::PhysicsObject::SetOrientation(Quaternion* q, Quaternion* other)
{
    std::vector<PhysicsActor*>& v = actors;
    if (!v.empty()) {
        struct Pair { Quaternion conj; Quaternion r; __forceinline Pair(Quaternion* q, Quaternion* other) : r(Quaternion::Multiply(*q, *other->Conjugate(&conj))) {} };
        Pair local(q, other);

        local.r.Normalize();
        PhysicsActor** it = v.begin();
        while (it != v.end(*(PhysicsActor** volatile*)&local.conj.y)) {
            if (!(*it)->vf3C())
                (*it)->SetGlobalOrientation(&local.r);
            ++it;
        }
    }
}




