class LookupData {
public:
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual bool f30(void*, const char*);
    int FUN_0094E080(int);
};
struct Value { int type; int unk4; double number; };
typedef struct { int pad[5]; LookupData** unk14; } Object;
// Checks the candidate list state and looks up its associated entry.
// FUNCTION: 0x009AE730
bool __fastcall FUN_009AE730(Object* self) {
    if (*self->unk14) {
    Value value;
    value.type = 0;
    if (!(*self->unk14)->f30(&value, "_global.gfx_ime_candidate_list_state")) {
        value.type = 3;
        value.number = 0.0;
    }
    return (*self->unk14)->FUN_0094E080(9999) && value.number == 2.0;
    }
    return false;
}
