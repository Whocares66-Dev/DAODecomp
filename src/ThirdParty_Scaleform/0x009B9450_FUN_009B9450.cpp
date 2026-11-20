template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); };
class GASBooleanObject : public GASObject {
public:
    char pad0[0x1c];
    unsigned char value;
    GASBooleanObject(int arg) throw();
    void FUN_009B93E0(int arg);
};
// FUNCTION: 0x009B9450
GASBooleanObject::GASBooleanObject(int arg) throw() : GASObject(0) {
    value = 0;
    FUN_009B93E0(arg);
}

