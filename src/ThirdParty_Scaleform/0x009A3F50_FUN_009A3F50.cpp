template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASCFunctionObject : public GASObject { public: GASCFunctionObject(int*); virtual ~GASCFunctionObject(); };
class GASTextFormatCtorFunction : public GASCFunctionObject { public: GASTextFormatCtorFunction(int); };
extern int FUN_009A3150;
// FUNCTION: 0x009A3F50
GASTextFormatCtorFunction::GASTextFormatCtorFunction(int) : GASCFunctionObject(&FUN_009A3150) {}
