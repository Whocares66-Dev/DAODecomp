// Candidate for 0x009BE070 GASStageProto::GASStageProto. Check: python tools/daocheck.py <this file>

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASStageObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B52914;
class GASStageProto : public GASPrototype<GASStageObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASStageProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

// FUNCTION: 0x009BE070
GASStageProto::GASStageProto(int* a, int b, int c)
    : GASPrototype<GASStageObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASStageProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASStageProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B52914, b);
}
