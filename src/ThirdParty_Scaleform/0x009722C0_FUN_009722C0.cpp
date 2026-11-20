template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[4]; };
class GASButtonObject { public: int pad[4]; int vfunction13(int*, int*, char*, char*); };
class GASEnvironment;
extern int DAT_00B4DB6C;
struct Val { unsigned char t; unsigned char p1, p2, p3; unsigned char b; int x, y; void FUN_00983360(); };
class GASButtonProto : public GASPrototype<GASButtonObject, GASEnvironment>, public GASButtonObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASButtonProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// FUNCTION: 0x009722C0
GASButtonProto::GASButtonProto(int* a, int b, int c)
    : GASPrototype<GASButtonObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASButtonProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASButtonProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B4DB6C, b);
    *(char*)&c = 3;
    Val v;
    v.t = 2;
    v.b = 1;
    vfunction13(a, (int*)(*a + 0x1d4), (char*)&v, (char*)&c);
    if (v.t >= 5) v.FUN_00983360();
}
