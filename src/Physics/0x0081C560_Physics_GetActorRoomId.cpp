class Physics {
public:
    class RoomInfo {
    public:
        int pad0[5];
        int roomId;
    };
    class RoomRef {
    public:
        virtual void vf00();
        int pad4[0x95];
        RoomInfo* info;
    };
    class ActorBody {
    public:
        virtual void vf00();
        virtual RoomRef* vf04();
    };
    class ActorLink {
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
        virtual ActorBody* vf48();
    };
    class ActorHolder {
    public:
        int unk0;
        ActorLink* link4;
        int unk8;
    };
    class PhysicsObject {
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
        virtual short vf58();
        ActorHolder* holder;
    };
    static int __cdecl GetActorRoomId(PhysicsObject* actor);
};

// FUNCTION: 0x0081C560
int __cdecl Physics::GetActorRoomId(PhysicsObject* actor) {
    if (actor && actor->holder) {
        if (actor->vf58() != 4) {
            ActorHolder* h = actor->holder;
            if (h->link4) {
                int result = -1;
                ActorBody* x = h->link4->vf48();
                if (x) {
                    RoomRef* y = x->vf04();
                    if (y && y->info) {
                        result = y->info->roomId;
                    }
                }
                return result;
            }
            return h->unk8;
        }
    }
    return -1;
}
