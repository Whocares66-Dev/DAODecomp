template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    int pad2[7];
    GASObject(int) throw();
    void vfunction16(int, int);
};
class GASTextFieldObject : public GASObject {
public:
    volatile int unk30; int unk34; volatile int unk38;
    GASTextFieldObject(int, int) throw();
};
// Initializes a text field object and its associated object state.
// FUNCTION: 0x009297C0
GASTextFieldObject::GASTextFieldObject(int a, int b) throw() : GASObject(0) {
    unk30 = 0; unk34 = 0; unk38 = 0;
    ((GASObject*)((char*)this + 16))->GASObject::vfunction16(a, b);
}




