void __cdecl _invalid_parameter_noinfo();
class CLCDOutput { public: void LockScreen(int); };
class LogitechLCDState : public CLCDOutput { public: void Reset(); char pad[0xd0]; };
struct Vec;
struct Iter {
 Vec* owner;
 int* ptr;
 __forceinline Iter(Vec* v, int* p): owner(v), ptr(p) {}
 __forceinline Iter operator+(int n) const;
 __forceinline int& operator*() const;
};
struct Vec { int unk0; int* first; int* last;
 __forceinline Iter begin() { int* p = first; if (p > last) _invalid_parameter_noinfo(); return Iter(this, p); }
};
__forceinline Iter Iter::operator+(int n) const {
 Iter r(*this); r.ptr += n;
 if (r.ptr > owner->last || r.ptr < owner->first) _invalid_parameter_noinfo();
 return r;
}
__forceinline int& Iter::operator*() const {
 if (ptr >= owner->last) _invalid_parameter_noinfo();
 return *ptr;
}
class KeyboardLCDTarget {
public:
 char pad[0x214]; LogitechLCDState state; int unk2E4; Vec vec; int unk2F4; int unk2F8; int unk2FC;
 int FUN_008978D0(int index);
};
// Selects a screen by index and locks it.
// FUNCTION: 0x008978D0
int KeyboardLCDTarget::FUN_008978D0(int index) {
 if (index >= unk2F8) return 0;
 unk2E4 = *(vec.begin() + index);
 state.Reset();
 state.LockScreen(unk2E4);
 unk2FC = index;
 return 1;
}

