struct Rect { float x1,y1,x2,y2; };
class FUN_009966E0_owner { public: Rect* FUN_009966E0(); };
class GFxEditTextCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual bool vfunction4();
 char pad[0x88]; unsigned short unk8C; char pad8E[0xe]; FUN_009966E0_owner* unk9C;
 bool FUN_0092B020(float* point, unsigned char flags);
};
// Tests whether a point is inside the character bounds, subject to its flags.
// FUNCTION: 0x0092B020
bool GFxEditTextCharacter::FUN_0092B020(float* point, unsigned char flags) {
 if ((unsigned char)(unk8C >> 11) % 2u) return false;
 if ((flags & 2) && !vfunction4()) return false;
 Rect* r = unk9C->FUN_009966E0();
 return point[0] <= r->x2 && point[0] >= r->x1 && point[1] <= r->y2 && point[1] >= r->y1;
 return false;
}




