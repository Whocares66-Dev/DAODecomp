template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASSelection;
class GASEnvironment;
extern int DAT_00B52C20;
class GASSelectionProto : public GASPrototype<GASSelection, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASSelectionProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009BF310
GASSelectionProto::GASSelectionProto(int* a, int b, int c)
    : GASPrototype<GASSelection, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASSelectionProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASSelectionProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B52C20, b);
}
