namespace Physics {

class NxActor {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf4A(); virtual void vf4B();
    virtual void vf4C(); virtual void vf4D(); virtual void vf4E(); virtual void vf4F();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53();
    virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57();
    virtual void vf58();
    virtual void SetKinematicOn(int flags);   // slot 0x164
    virtual void SetKinematicOff(int flags);  // slot 0x168
};

class PhysicsScene {
public:
    void RemoveDynamicActor(void* actor);
    void AddDynamicActor(void* actor);
};

}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace Physics {

class PhysicsActor {
public:
    virtual ~PhysicsActor();
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34();
    virtual bool IsDynamic();
    void SetKinematic(bool on);
private:
    int pad4;
    PhysicsScene* scene;
    int pad0C;
    NxActor** actorFirst;
    NxActor** actorLast;
    int pad18[10];
public:
    int unk40;
};

}

// FUNCTION: 0x0081E330
void Physics::PhysicsActor::SetKinematic(bool on)
{
    if (unk40 != 2) {
        bool dyn = IsDynamic();
        if (on) {
            if (dyn) {
                scene->RemoveDynamicActor(this);
            }
            NxActor** first = actorFirst;
            unsigned int n = 0;
            NxActor** pp;
            if (first == 0 || (n = (unsigned int)(actorLast - first)) == 0) {
                pp = &ECBase::ECDynArray<NxActor*>::s_default;
            } else {
                if (!(n > 0)) {
                    _invalid_parameter_noinfo();
                }
                pp = actorFirst;
            }
            (*pp)->SetKinematicOn(0x80);
            unk40 = 1;
            return;
        }
        if (!dyn) {
            scene->AddDynamicActor(this);
        }
        NxActor** first = actorFirst;
        unsigned int n = 0;
        NxActor** pp;
        if (first == 0 || (n = (unsigned int)(actorLast - first)) == 0) {
            pp = &ECBase::ECDynArray<NxActor*>::s_default;
        } else {
            if (!(n > 0)) {
                _invalid_parameter_noinfo();
            }
            pp = actorFirst;
        }
        (*pp)->SetKinematicOff(0x80);
        unk40 = 0;
    }
}
