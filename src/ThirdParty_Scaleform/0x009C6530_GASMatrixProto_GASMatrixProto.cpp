template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASMatrixObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B53CE8;
class GASMatrixProto : public GASPrototype<GASMatrixObject, GASEnvironment>, public GASMatrixObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASMatrixProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009C6530
GASMatrixProto::GASMatrixProto(int* a, int b, int c)
    : GASPrototype<GASMatrixObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASMatrixProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASMatrixProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B53CE8, b);
}
