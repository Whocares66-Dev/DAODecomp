template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASStyleSheetObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B508E0;
class GASStyleSheetProto : public GASPrototype<GASStyleSheetObject, GASEnvironment>, public GASStyleSheetObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASStyleSheetProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009AE500
GASStyleSheetProto::GASStyleSheetProto(int* a, int b, int c)
    : GASPrototype<GASStyleSheetObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASStyleSheetProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASStyleSheetProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B508E0, b);
}
