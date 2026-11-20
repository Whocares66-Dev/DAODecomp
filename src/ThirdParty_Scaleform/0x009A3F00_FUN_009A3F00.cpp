template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASTextFormatObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B4FC20;
class GASTextFormatProto : public GASPrototype<GASTextFormatObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASTextFormatProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009A3F00
GASTextFormatProto::GASTextFormatProto(int* a, int b, int c)
    : GASPrototype<GASTextFormatObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASTextFormatProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASTextFormatProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B4FC20, b);
}
