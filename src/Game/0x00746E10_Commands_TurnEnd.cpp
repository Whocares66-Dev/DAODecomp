class MovementController {
public:
    void SetDesiredFacing(float* facing);
    void SetState(int state);
};

class CommandObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual char* GetCreature();
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    int TurnEnd(void* command, void* object);
};

__declspec(align(16)) struct FacingVec {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x00746E10
int Commands::TurnEnd(void* command, void* object)
{
    char* creature = ((CommandObject*)object)->GetCreature();
    if (creature != 0) {
        FacingVec facing;
        facing.x = 0.0f;
        facing.y = 0.0f;
        facing.z = 0.0f;
        ((MovementController*)(creature + 0xa30))->SetDesiredFacing((float*)&facing);
        ((MovementController*)(creature + 0xa30))->SetState(0);
    }
    return EndShared(command, object);
}
