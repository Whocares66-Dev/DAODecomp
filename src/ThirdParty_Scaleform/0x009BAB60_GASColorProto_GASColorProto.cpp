template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASColorObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B520AC;
class GASColorProto : public GASPrototype<GASColorObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASColorProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009BAB60
GASColorProto::GASColorProto(int* a, int b, int c)
    : GASPrototype<GASColorObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASColorProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASColorProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B520AC, b);
}
