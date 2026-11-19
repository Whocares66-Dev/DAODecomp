namespace FacialAnimation {
struct Elem { int d[22]; };
class FacialAnimationPlayer {
public:
    char pad0[0x14];
    Elem* unk14;
    Elem* first;
    Elem* last;
    int Count() { return !first ? (int)first : (int)(last - first); }
    void GetMemoryFootprint(int* size, int unused);
};
}

// FUNCTION: 0x0084EE40
void FacialAnimation::FacialAnimationPlayer::GetMemoryFootprint(int* size, int unused)
{
    *size = *size + Count() * 0x58 + 0xf8;
}
