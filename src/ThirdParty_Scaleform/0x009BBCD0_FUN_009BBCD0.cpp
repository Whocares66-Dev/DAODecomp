template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    int pad2[7];
    volatile int unk30;
    GASObject(int) throw();
};
class GASMovieClipLoader : public GASObject {
public:
    virtual ~GASMovieClipLoader() throw();
    GASMovieClipLoader(int) throw();
    void FUN_009BAD80(int);
};
// FUNCTION: 0x009BBCD0
GASMovieClipLoader::GASMovieClipLoader(int arg) throw() : GASObject(0) {
    unk30 = 0;
    FUN_009BAD80(arg);
}
