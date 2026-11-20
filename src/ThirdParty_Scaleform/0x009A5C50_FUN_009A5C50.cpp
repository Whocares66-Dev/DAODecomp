template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASBitmapData { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B501A8;
class GASBitmapDataProto : public GASPrototype<GASBitmapData, GASEnvironment>, public GASBitmapData {
public:
    static int vftable;
    static int vftable_at_10;
    GASBitmapDataProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// Initializes the bitmap data prototype and its method table.
// FUNCTION: 0x009A5C50
GASBitmapDataProto::GASBitmapDataProto(int* a, int b, int c)
    : GASPrototype<GASBitmapData, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASBitmapDataProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASBitmapDataProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B501A8, b);
}
