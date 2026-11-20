struct State {
    unsigned char flags;
    struct Object {
        int unk0, unk4;
        struct Operations { void (__thiscall *retain)(Object*); void (__thiscall *release)(Object*); } *ops;
    } *object;
    int unk8, unkC;
    float values[6];
    void FUN_009CEB90(unsigned char);
    void FUN_009CEEF0(unsigned char flags, Object* object, const float* values);
};

float FUN_00920110(float);
// Updates the referenced object and copies and normalizes its transform values.
// FUNCTION: 0x009CEEF0
void State::FUN_009CEEF0(unsigned char f, Object* o, const float* v) {
    if (!(flags & 0x10) || o != object) {
        FUN_009CEB90(f);
        object = o;
        if (o) o->ops->retain(o);
    }
    for (int i = 0; i < 6; ++i) values[i] = v[i];
    values[2] = FUN_00920110(values[2]);
    values[5] = FUN_00920110(values[5]);
}


