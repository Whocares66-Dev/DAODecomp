namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct Unnamed009223C0 { int a,b,c; char d; char pad[3]; Unnamed009223C0(const Unnamed009223C0&) throw(); };
struct Unnamed0091FE90 {
 Unnamed009223C0 elems[5]; unsigned char a50;
 Unnamed0091FE90* FUN_0091FE90(const Unnamed0091FE90&);
 void* operator new(unsigned int n) throw() { return GMemory::Alloc(n); }
};
struct Unnamed00924DD0 { int pad0[14]; Unnamed0091FE90* field38; void FUN_00924DD0(const Unnamed0091FE90& src); };
// Copies the supplied object into the existing or newly allocated object.
// FUNCTION: 0x00924DD0
void Unnamed00924DD0::FUN_00924DD0(const Unnamed0091FE90& src) {
 if (!field38) {
 field38 = new Unnamed0091FE90(src); return; }
 field38->FUN_0091FE90(src);
}



