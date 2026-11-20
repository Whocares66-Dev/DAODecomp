template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASCFunctionObject : public GASObject { public: GASCFunctionObject(int*); virtual ~GASCFunctionObject(); };
class GASStyleSheetCtorFunction : public GASCFunctionObject {
public:
    GASStyleSheetCtorFunction(int);
    virtual ~GASStyleSheetCtorFunction();
};
extern int FUN_009AE1D0();
// FUNCTION: 0x009AE540
GASStyleSheetCtorFunction::GASStyleSheetCtorFunction(int) : GASCFunctionObject((int*)FUN_009AE1D0) {}
