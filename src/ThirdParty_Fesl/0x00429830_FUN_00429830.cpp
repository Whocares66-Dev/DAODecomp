// Source class names are unrecovered. The outer type uses the constructor address;
// each unk member type identifies an embedded polymorphic subobject by its offset.
// No semantic class or method name is proposed. The constructor and embedded
// constructors generate all vtable stores; ZeroInitialized models scalar defaults.
template<class T> struct ZeroInitialized {
    T value;
    __forceinline ZeroInitialized() : value(0) {}
};
class FUN_00429830 {
public:
    virtual void vf00();
    virtual void vf04();
    struct unk04_type { virtual void vf00(); int pad04[0x80/4]; } unk04;
    struct unk88_type { virtual void vf00(); int pad04[0x118/4]; } unk88;
    struct unk1A4_type { virtual void vf00(); int pad04[0x1c/4]; } unk1A4;
    struct unk1C4_type {
        virtual void vf00();
        ZeroInitialized<unsigned> unk04;
        ZeroInitialized<unsigned short> unk08;
        unsigned short unk0A;
        int pad0C[2];
    } unk1C4;
    struct unk1D8_type {
        virtual void vf00();
        ZeroInitialized<unsigned> unk04, unk08, unk0C, unk10;
    } unk1D8;
    struct unk1EC_type { virtual void vf00(); int pad04[2]; } unk1EC;
    struct unk1F8_type {
        virtual void vf00();
        ZeroInitialized<unsigned> unk04, unk08;
    } unk1F8;
    struct unk204_type { virtual void vf00(); int pad04[5]; } unk204;
    struct unk21C_type { virtual void vf00(); int pad04[0x54/4]; } unk21C;
    FUN_00429830();
};
// Initializes the embedded FESL interfaces and their scalar state.
// FUNCTION: 0x00429830
FUN_00429830::FUN_00429830() {}
