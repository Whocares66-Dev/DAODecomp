struct Pair8 { unsigned a, b; };
class GFxSpriteDef {
public:
    int pad0[7];
    volatile int count;
    Pair8* data;
    void vfunction14(const Pair8& value);
};
// FUNCTION: 0x0096BE80
void GFxSpriteDef::vfunction14(const Pair8& value) {
    Pair8* dst = data + count;
    *dst = value;
}
