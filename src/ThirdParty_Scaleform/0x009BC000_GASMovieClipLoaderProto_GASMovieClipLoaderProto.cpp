template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASMovieClipLoader;
class GASEnvironment;
extern int DAT_00B52328;
class GASMovieClipLoaderProto : public GASPrototype<GASMovieClipLoader, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASMovieClipLoaderProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009BC000
GASMovieClipLoaderProto::GASMovieClipLoaderProto(int* a, int b, int c)
    : GASPrototype<GASMovieClipLoader, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASMovieClipLoaderProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASMovieClipLoaderProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B52328, b);
}
