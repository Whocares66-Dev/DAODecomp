template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASCFunctionObject : public GASObject { public: GASCFunctionObject(int*); virtual ~GASCFunctionObject(); };
class GASFunctionCtorFunction : public GASCFunctionObject {
public:
    GASFunctionCtorFunction(int*);
    virtual ~GASFunctionCtorFunction();
};
extern int FUN_00982560;
// FUNCTION: 0x009825B0
GASFunctionCtorFunction::GASFunctionCtorFunction(int*) : GASCFunctionObject(&FUN_00982560) {}
