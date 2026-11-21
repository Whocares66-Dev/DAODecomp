struct Object;
struct Methods {
    void (__fastcall *first)(Object*);
    void (__fastcall *second)(Object*, int);
};
struct Object { int unk0, unk4; Methods* unk8; };

template<class T> struct GPtr {
 T* p;
 __forceinline GPtr(const GPtr& other) { T* q = (Object* volatile&)other.p; if(q) q->unk8->first(q); p = other.p; }
 __forceinline void release() throw() { if(p) p->unk8->second(p,0); }
 __forceinline void clear() { if(p) p->unk8->second(p,0); p=0; }
};
struct State { int pad0[7]; GPtr<Object> unk1C; };
void __fastcall FUN_00998DA0(Object*);
// Releases the object held at offset 0x1c.
// FUNCTION: 0x00998ED0
void __fastcall FUN_00998ED0(State* state) {
 if(state->unk1C.p) {
  GPtr<Object> p(state->unk1C);
  state->unk1C.clear();
  FUN_00998DA0(p.p);
  p.release();
 }
}
