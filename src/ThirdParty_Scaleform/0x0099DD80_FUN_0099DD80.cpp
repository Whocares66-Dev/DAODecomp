template<class T, class E> class GASPrototype { public: GASPrototype(int*, int); int pad[3]; };
class GASObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B4F618;
class GASObjectProto : public GASPrototype<GASObject, GASEnvironment>, public GASObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASObjectProto(int*, int);
    void FUN_009825D0(int*, int*, int);
};
// Constructs the object prototype and registers its properties.
// FUNCTION: 0x0099DD80
GASObjectProto::GASObjectProto(int* a, int b)
    : GASPrototype<GASObject, GASEnvironment>(a, b) {
    *(int*)this = (int)&GASObjectProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASObjectProto::vftable_at_10;
    FUN_009825D0(a, &DAT_00B4F618, b);
}
