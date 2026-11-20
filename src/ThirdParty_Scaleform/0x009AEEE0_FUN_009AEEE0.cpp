template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: int pad[8]; };
class GASMovieClipLoader : public GASObject { public: GASMovieClipLoader(int); virtual ~GASMovieClipLoader(); };
namespace {
class LangBarLoader : public GASMovieClipLoader {
public:
    int unk34;
    int* unk38;
    LangBarLoader(int, int*, int);
    virtual ~LangBarLoader();
};
// Initializes the loader and its two associated values.
// FUNCTION: 0x009AEEE0
LangBarLoader::LangBarLoader(int a, int* b, int c) : GASMovieClipLoader(c), unk34(a), unk38(b) {}
}
