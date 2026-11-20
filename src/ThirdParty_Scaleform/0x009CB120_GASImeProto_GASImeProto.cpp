// Candidate for 0x009CB120 GASImeProto::GASImeProto. Check: python tools/daocheck.py <this file>

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASIme;
class GASEnvironment;
extern int DAT_00B54960;

class GASImeProto : public GASPrototype<GASIme, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASImeProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

// FUNCTION: 0x009CB120
GASImeProto::GASImeProto(int* a, int b, int c)
    : GASPrototype<GASIme, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASImeProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASImeProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B54960, b);
}
