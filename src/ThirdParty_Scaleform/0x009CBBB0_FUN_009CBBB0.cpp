template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASExternalInterface;
class GASEnvironment;
class GASExternalInterfaceProto : public GASPrototype<GASExternalInterface, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASExternalInterfaceProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
extern int DAT_00B54C48;
// FUNCTION: 0x009CBBB0
GASExternalInterfaceProto::GASExternalInterfaceProto(int* a, int b, int c)
    : GASPrototype<GASExternalInterface, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASExternalInterfaceProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASExternalInterfaceProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B54C48, b);
}
