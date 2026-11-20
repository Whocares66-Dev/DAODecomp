template<class T, class E> class GASPrototype { public: GASPrototype(int*, int*, int*); int pad[3]; };
class GASStringObject;
class GASEnvironment;
extern int DAT_00C1A8C0;
class GASStringProto : public GASPrototype<GASStringObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASStringProto(int*, int*, int*);
    void FUN_009AC430(int*, int*, int*);
};
// FUNCTION: 0x009B5A60
GASStringProto::GASStringProto(int* a, int* b, int* c)
    : GASPrototype<GASStringObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASStringProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASStringProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00C1A8C0, b);
}
