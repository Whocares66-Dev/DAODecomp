template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[4]; };
class GASDate;
class GASEnvironment;
extern int DAT_00B53678;
class GASDateProto : public GASPrototype<GASDate, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASDateProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009C3580
GASDateProto::GASDateProto(int* a, int b, int c)
    : GASPrototype<GASDate, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASDateProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASDateProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B53678, b);
}
