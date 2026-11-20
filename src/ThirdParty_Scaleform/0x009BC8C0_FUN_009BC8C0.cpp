template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASFunctionObject : public GASObject { public: GASFunctionObject(int); virtual ~GASFunctionObject(); };
class GASCFunctionObject : public GASFunctionObject { public: GASCFunctionObject(int*); };
class GASLoadVarsLoaderCtorFunction : public GASCFunctionObject { public: GASLoadVarsLoaderCtorFunction(int); };
void FUN_009BC410();
// FUNCTION: 0x009BC8C0
GASLoadVarsLoaderCtorFunction::GASLoadVarsLoaderCtorFunction(int) : GASCFunctionObject((int*)FUN_009BC410) {}
