void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* where) { return where; }

namespace Physics {

class ActorUserRecord {
public:
    ActorUserRecord();
    int unk0;
    int unk4;
    int roomId;
};

class ActorBase {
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
    virtual short GetState58();
    ActorUserRecord* userRec;
};

class Physics {
public:
    static void __cdecl SetActorRoomId(void* actor, int roomId);
};

}

// FUNCTION: 0x0081C6E0
void __cdecl Physics::Physics::SetActorRoomId(void* actor, int roomId) {
    if (actor != 0) {
        ::Physics::ActorBase* a = (::Physics::ActorBase*)actor;
        if (a->GetState58() != 4) {
            if (a->userRec == 0) {
                if (roomId != 0) {
                    void* mem = operator_new(0x10);
                    ::Physics::ActorUserRecord* r = (mem != 0) ? new (mem) ::Physics::ActorUserRecord() : 0;
                    r->roomId = roomId;
                    a->userRec = r;
                }
            } else {
                a->userRec->roomId = roomId;
            }
        }
    }
}
