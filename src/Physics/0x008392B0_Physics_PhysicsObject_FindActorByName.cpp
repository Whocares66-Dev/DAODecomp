extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};

template <class T>
class ECDynArray {
public:
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T* GetAt(unsigned int index) {
        return index < size() ? &(*this)[index] : &s_default;
    }
    T* first;
    T* last;
    static T s_default;
};
}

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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual ECBase::ECString* GetName();
};

class PhysicsObject {
public:
    int scene;
    int unk4;
    int unk8;
    ECBase::ECDynArray<PhysicsActor*> actors;
    void* FindActorByName(void* name);
};

}

// FUNCTION: 0x008392B0
void* Physics::PhysicsObject::FindActorByName(void* name)
{
    for (unsigned int i = 0; i < actors.size(); ++i) {
        if (actors.GetAt(i)[0]->GetName()->operator==(name))
            return *actors.GetAt(i);
    }
    return 0;
}
