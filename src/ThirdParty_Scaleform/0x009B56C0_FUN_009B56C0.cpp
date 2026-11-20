class GASObject {
public:
    int vftable0;
    int pad04[3];
    int vftable10;
    int pad14[7];
    GASObject(int);
};
class GASInput {
public:
    int pad0[30];
    struct { int pad0[4]; int* value; }* field78;
};
class GASStringObject : public GASObject {
public:
    int* unk30;
    GASStringObject(int);
    void FUN_009B4C10(int);
    static int vftable;
    static int vftable_at_10;
};
// FUNCTION: 0x009B56C0
GASStringObject::GASStringObject(int value) : GASObject(0)
{
    vftable0 = (int)&GASStringObject::vftable;
    vftable10 = (int)&GASStringObject::vftable_at_10;
    GASInput* input = (GASInput*)value;
    unk30 = input->field78->value;
    ++unk30[3];
    FUN_009B4C10(value);
}
