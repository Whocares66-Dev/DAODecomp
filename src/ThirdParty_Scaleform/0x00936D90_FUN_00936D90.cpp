struct Obj;
struct Info { int pad0; void (__fastcall *destroy)(Obj*, int); };
struct Obj { int unk0; int unk4; Info* info; };
struct State {
    Obj** current; Obj** last;
    void Pop(unsigned n);
};
void __fastcall FUN_00936220(State* s);

// Pops n entries off a segmented stack, destroying each one.
// FUNCTION: 0x00936D90
void State::Pop(unsigned n) {
    for (; n > 0; n--) {
        Obj* o = *current;
        if (o)
            o->info->destroy(o, 0);
        current--;
        if (current < last)
            FUN_00936220(this);
    }
}
