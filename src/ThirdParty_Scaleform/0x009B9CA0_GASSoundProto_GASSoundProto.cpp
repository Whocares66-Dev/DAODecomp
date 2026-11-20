template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASEnvironment;
extern int DAT_00B51E20;
class GASSoundProto : public GASPrototype<class GASSoundObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASSoundProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009B9CA0
GASSoundProto::GASSoundProto(int* a, int b, int c)
    : GASPrototype<GASSoundObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASSoundProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASSoundProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B51E20, b);
}
