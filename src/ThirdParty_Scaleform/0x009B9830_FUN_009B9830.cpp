template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASBooleanObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B51B84;
class GASBooleanProto : public GASPrototype<GASBooleanObject, GASEnvironment>, public GASBooleanObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASBooleanProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009B9830
GASBooleanProto::GASBooleanProto(int* a, int b, int c)
    : GASPrototype<GASBooleanObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASBooleanProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASBooleanProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B51B84, b);
}

