template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); };
struct Source;
class GASAsBroadcaster : public GASObject {
public:
    int pad[7];
    volatile int unk30;
    int unk34;
    int unk38;
    GASAsBroadcaster(Source* source) throw();
};
class FUN_009A4120_Class { public: void FUN_009A4120(Source* source); };
// Initializes the broadcaster and attaches the source.
// FUNCTION: 0x009A4B00
GASAsBroadcaster::GASAsBroadcaster(Source* source) throw() : GASObject(0) {
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    ((FUN_009A4120_Class*)this)->FUN_009A4120(source);
}


