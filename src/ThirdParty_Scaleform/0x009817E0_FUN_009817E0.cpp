template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASFunctionObject : public GASObject { public: GASFunctionObject(int); virtual ~GASFunctionObject(); };
// FUNCTION: 0x009817E0
GASFunctionObject::GASFunctionObject(int) : GASObject(0) {}
