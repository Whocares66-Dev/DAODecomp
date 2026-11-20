template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASFunctionObject : public GASObject { public: GASFunctionObject(int); virtual ~GASFunctionObject(); };
class GASCFunctionObject : public GASFunctionObject {
public:
    int pad[7];
    GASCFunctionObject(int);
    virtual ~GASCFunctionObject();
    int unk30;
};

// FUNCTION: 0x00981860
GASCFunctionObject::GASCFunctionObject(int) : GASFunctionObject(0), unk30(0) {}
