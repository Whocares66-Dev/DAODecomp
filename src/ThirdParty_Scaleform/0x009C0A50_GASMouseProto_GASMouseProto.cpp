template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASMouse;
class GASEnvironment;
extern int DAT_00B52F74;
class GASMouseProto : public GASPrototype<GASMouse, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASMouseProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009C0A50
GASMouseProto::GASMouseProto(int* a, int b, int c)
    : GASPrototype<GASMouse, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASMouseProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASMouseProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B52F74, b);
}
