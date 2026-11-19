// Candidate for 0x00838E80 Physics::TriggerEventObjImp::GetActorUserData.

namespace Physics {
class TriggerEventObj {
public:
    virtual ~TriggerEventObj();
    virtual void ReadShape() = 0;
    virtual void* GetActorUserData() = 0;
};

class TriggerEventObjImp : public TriggerEventObj {
public:
    virtual void ReadShape();
    virtual void* GetActorUserData();
    int pad4[3];
    struct Inner {
        int unk0;
        void* unk4;
    };
    Inner* unk10;
};
}

// FUNCTION: 0x00838E80
void* Physics::TriggerEventObjImp::GetActorUserData()
{
    if (unk10 != 0) {
        return unk10->unk4;
    }
    return 0;
}
