template<class T, class E> class GASPrototype { public: GASPrototype(int*, int*); int pad[3]; };
class GASObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B4F618;
class GASObjectProto : public GASPrototype<GASObject, GASEnvironment>, public GASObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASObjectProto(int* a, int* b);
    void FUN_0099D700(int*, int*);
};
// FUNCTION: 0x0099DDC0
GASObjectProto::GASObjectProto(int* a, int* b)
    : GASPrototype<GASObject, GASEnvironment>(a, b) {
    *(int*)this = (int)&GASObjectProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASObjectProto::vftable_at_10;
    FUN_0099D700(a, &DAT_00B4F618);
}
