template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASObject { public: int pad[4]; };
class GASArrayObject : public GASObject {};
class GASEnvironment;
class GASArrayProto : public GASPrototype<GASArrayObject, GASEnvironment>, public GASArrayObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASArrayProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009B8E20
GASArrayProto::GASArrayProto(int* a, int b, int c)
    : GASPrototype<GASArrayObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASArrayProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASArrayProto::vftable_at_10;
    FUN_009AC430(a, (int*)0x00B518D0, b);
}
