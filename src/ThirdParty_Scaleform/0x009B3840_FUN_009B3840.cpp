// Candidate for 0x009B3840 FUN_009B3840. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASNumberObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B50E84;
class GASNumberProto : public GASPrototype<GASNumberObject, GASEnvironment>, public GASNumberObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASNumberProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

// FUNCTION: 0x009B3840
GASNumberProto::GASNumberProto(int* a, int b, int c)
    : GASPrototype<GASNumberObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASNumberProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASNumberProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B50E84, b);
}
