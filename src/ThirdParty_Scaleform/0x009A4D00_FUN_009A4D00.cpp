template<class T, class U> class GASPrototype {
public:
    GASPrototype(int*, int, int);
    int pad[3];
};
class GASAsBroadcaster { public: int pad[4]; };
class GASAsBroadcasterProto : public GASPrototype<GASAsBroadcaster, int>, public GASAsBroadcaster {
public:
    static int vftable;
    static int vftable_at_10;
    GASAsBroadcasterProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009A4D00
GASAsBroadcasterProto::GASAsBroadcasterProto(int* p, int a, int b)
    : GASPrototype<GASAsBroadcaster, int>(p, a, b) {
    *(int*)this = (int)&GASAsBroadcasterProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASAsBroadcasterProto::vftable_at_10;
    FUN_009AC430(p, (int*)0x00B4FF54, a);
}
