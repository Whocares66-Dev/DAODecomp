struct Pair { int x,y; };
struct Edge { int a,b,c; };
struct Face { int a,b,c,d,id,e; };
struct Flag { char value; char pad[39]; };
struct FUN_009F3600_this { void FUN_009F3600(const Pair*); };
unsigned* __fastcall FUN_009EB170(unsigned*);
struct ScaleformObject {
 char pad0[0x84]; Flag* flags; int flagCount; char active; char pad8d[3]; int unk90;
 char pad94[0x88]; unsigned pairCount; char pad120[8]; Pair** pairs;
 char pad12c[0x4c]; unsigned faceCount; char pad17c[8]; Face** faces;
 char pad188[0x2c]; unsigned edgeCount; char pad1b8[8]; Edge** edges;
 void FUN_009E9FE0(unsigned);
 void FUN_009F3660(int,int,int,int);
 ScaleformObject* FUN_009EB1E0(ScaleformObject*, Flag*, int);
};
// Initializes the object and copies indexed entries from another object.
// FUNCTION: 0x009EB1E0
ScaleformObject* ScaleformObject::FUN_009EB1E0(ScaleformObject* src, Flag* f, int count) {
 FUN_009EB170((unsigned*)this);
 unk90=0; flags=f; flagCount=count;
 if (f && !count) flags=0;
 active=0;
 for (unsigned i=0;i<src->pairCount;++i)
  ((FUN_009F3600_this*)this)->FUN_009F3600(&src->pairs[i>>10][i&1023]);
 count = flags ? flagCount : 0;
 for (unsigned j=0;j<src->faceCount;++j) {
  unsigned id=src->faces[j>>6][j&63].id-1;
  if ((int)id<count && flags[id].value) { id |= 0x40000000; active=1; }
  src->FUN_009E9FE0(j);
  unsigned n=src->edgeCount;
  for(unsigned k=0;k<n;++k) {
   Edge* e=&src->edges[k>>10][k&1023];
   FUN_009F3660(e->a,e->b,e->c,id);
  }
 }
 return this;
}
