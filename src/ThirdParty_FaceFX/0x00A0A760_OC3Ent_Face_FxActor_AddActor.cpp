namespace OC3Ent { namespace Face {
class FxActor {
public:
    int unk0;
    int unk4;
    static FxActor* FindActor(int* name);
    static bool AddActor(FxActor* actor);
};
} }
extern class {
public:
    void FUN_00A0A320(OC3Ent::Face::FxActor** actor);
} *DAT_00C4BD40;

// FUNCTION: 0x00A0A760
bool OC3Ent::Face::FxActor::AddActor(FxActor* actor)
{
    if (DAT_00C4BD40 && actor && !FindActor(&actor->unk4)) {
        DAT_00C4BD40->FUN_00A0A320(&actor);
        return true;
    }
    return false;
}


