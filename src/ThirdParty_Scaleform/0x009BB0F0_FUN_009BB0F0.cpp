template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASFunctionObject : public GASObject { public: GASFunctionObject(int); virtual ~GASFunctionObject(); };
class GASCFunctionObject : public GASFunctionObject { public: GASCFunctionObject(int*); virtual ~GASCFunctionObject(); };
class GASMovieClipLoaderCtorFunction : public GASCFunctionObject { public: GASMovieClipLoaderCtorFunction(int); virtual ~GASMovieClipLoaderCtorFunction(); };
extern int FUN_009bad10;
// FUNCTION: 0x009BB0F0
GASMovieClipLoaderCtorFunction::GASMovieClipLoaderCtorFunction(int) : GASCFunctionObject(&FUN_009bad10) {}
