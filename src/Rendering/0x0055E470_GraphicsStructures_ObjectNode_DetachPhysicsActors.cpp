namespace Physics {
class PhysicsObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
};
}

namespace GraphicsStructures {
class ObjectNode;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    int first;
    int last;
    static T s_default;
    int Count() const { return first == 0 ? 0 : (last - first) >> 2; }
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void DetachPhysicsActors(void* arg);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    char pad0[0x10 - 4];
    ECBase::ECDynArray<ObjectNode*> children;  // +0x10
    char pad1[0x15c - 0x1c];
    Physics::PhysicsObject* physicsActor;  // +0x15c

};
}

// FUNCTION: 0x0055E470
void GraphicsStructures::ObjectNode::DetachPhysicsActors(void* arg)
{
    int count = children.Count();
    for (int i = 0; i < count; ++i) {
        ObjectNode** p;
        if ((unsigned)i < (unsigned)children.Count()) {
            p = (ObjectNode**)(children.first + i * 4);
        } else {
            p = &ECBase::ECDynArray<ObjectNode*>::s_default;
        }
        (*p)->DetachPhysicsActors(arg);
    }
    if (physicsActor != 0) {
        physicsActor->vf29();
    }
}



