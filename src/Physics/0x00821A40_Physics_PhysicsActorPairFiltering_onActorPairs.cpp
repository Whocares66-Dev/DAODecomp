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
    virtual unsigned short GetCollisionGroup();
};

struct PhysicsActorPair {
    PhysicsActor* actorA;
    PhysicsActor* actorB;
    unsigned char filtered;
    unsigned char pad[3];
};

class PhysicsActorPairFiltering {
public:
    static void __stdcall onActorPairs(PhysicsActorPair* pairs, int count);
};

// FUNCTION: 0x00821A40
void __stdcall PhysicsActorPairFiltering::onActorPairs(PhysicsActorPair* pairs, int count)
{
    static unsigned short s_collidingGroups[3] = { 4, 1, 6 };
    if ((unsigned int)count <= 0)
        return;
    {
        int* p = (int*)pairs + 1;
        int n = count;
        do {
            unsigned short a = ((PhysicsActor*)p[-1])->GetCollisionGroup();
            unsigned short b = ((PhysicsActor*)p[0])->GetCollisionGroup();
            unsigned int i = 0;
            do {
                if (((a == s_collidingGroups[i]) || (b == s_collidingGroups[i])) && (a != 3) && (b != 3))
                    break;
                i = i + 1;
            } while (i < 3);
            if (i == 3)
                *((unsigned char*)p + 4) = 1;
            p += 3;
            n = n - 1;
        } while (n != 0);
    }
}

}
