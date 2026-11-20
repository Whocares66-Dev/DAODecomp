struct GASValue { int data[4]; void FUN_00980E00(const GASValue*, unsigned char); };
struct GASRef;
struct GASRefVTable { void (__thiscall *addref)(GASRef*); void (__fastcall *release)(GASRef*, int); };
struct GASRef { int unk0, unk4; GASRefVTable* unk8; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw() {} GASRef* unk4; int pad[6]; };
template<class T> struct GRefCountBase { virtual ~GRefCountBase() throw() {} int pad[3]; };
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface { GASObject(int); };
template<class T> struct GPtr { T* p; __forceinline GPtr(T* src) { if(src) src->unk8->addref(src); p=src; } };
struct GASSuperObject : GASObject {
 GPtr<GASRef> unk30; GPtr<GASRef> unk34; int* unk38; GASValue unk3C;
 GASSuperObject(GASRef*, int*, GASValue*) throw();
};
// Initializes the super object and retains its referenced object.
// FUNCTION: 0x00939C30
GASSuperObject::GASSuperObject(GASRef* p, int* q, GASValue* v) throw() : GASObject(0), unk30(p), unk34(0), unk38(q) {

 unk3C.FUN_00980E00(v, 0);
 if (p) p->unk8->addref(p);
 if (unk4) unk4->unk8->release(unk4, 0);
 unk4 = p;
}




