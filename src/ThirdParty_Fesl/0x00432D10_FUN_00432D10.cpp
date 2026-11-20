struct State { int pad[29]; int unk74; };
struct Param { int unk00; int unk04; };
struct FeslObject {
    int pad00; State* state; int pad08[2]; int unk10; unsigned char active;
    void* FUN_00432D10(Param* param);
};
// Sets the state and copies the selected parameter value.
// FUNCTION: 0x00432D10
void* FeslObject::FUN_00432D10(Param* param) {
    State* s = state;
    if (param != 0) {
        s->unk74 = 3;
        active = 1;
        Param* selected = param->unk00 == 1 ? param : 0;
        unk10 = selected->unk04;
        return selected;
    } else {
        s->unk74 = 3;
        active = 1;
        unk10 = 0;
        return s;
    }
}

