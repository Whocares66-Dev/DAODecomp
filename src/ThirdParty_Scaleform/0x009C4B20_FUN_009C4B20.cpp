struct Argument;
struct Value {
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int data;
    int rest1, rest2;
    void FUN_00983360();
    void FUN_00983480(const Value*);
};
struct ScaleformObject {
    bool FUN_00920370(Argument*, const char*, Value*);
};

struct MatrixValues { Value a,b,c,d,tx,ty; };
// Reads the six matrix properties, supplying identity defaults.
// FUNCTION: 0x009C4B20
MatrixValues* __fastcall FUN_009C4B20(char* self, void*, Argument* arg, MatrixValues* out) {
    ScaleformObject* object = (ScaleformObject*)(self + 0x10);
    Value v;
    if (!object->FUN_00920370(arg, "a", &out->a)) { v.type=4; v.data=1; out->a.FUN_00983480(&v); if (v.type>=5) v.FUN_00983360(); }
    if (!object->FUN_00920370(arg, "b", &out->b)) { v.type=4; v.data=0; out->b.FUN_00983480(&v); if (v.type>=5) v.FUN_00983360(); }
    if (!object->FUN_00920370(arg, "c", &out->c)) { v.type=4; v.data=0; out->c.FUN_00983480(&v); if (v.type>=5) v.FUN_00983360(); }
    if (!object->FUN_00920370(arg, "d", &out->d)) { v.type=4; v.data=1; out->d.FUN_00983480(&v); if (v.type>=5) v.FUN_00983360(); }
    if (!object->FUN_00920370(arg, "tx", &out->tx)) { v.type=4; v.data=0; out->tx.FUN_00983480(&v); if (v.type>=5) v.FUN_00983360(); }
    if (!object->FUN_00920370(arg, "ty", &out->ty)) { v.type=4; v.data=0; out->ty.FUN_00983480(&v); if (v.type>=5) v.FUN_00983360(); }
    return out;
}

