struct Edge { int a,b,c; };
struct Face { int a,b,c,d,e,f,g,h,i,j,k,l,m; char flags[4]; int q; Face(int x,int y,int z,int w,unsigned count) : a(x), b(y), c(z), d(x), e(y), f(z), g(count) { h=i=j=-1; k=l=m=-1; flags[0]=flags[1]=flags[2]=0; q=w; } };
struct PageTable { unsigned count, capacity, unk8; void** pages; int unk10; void FUN_009EDA30(unsigned); void FUN_009F2350(unsigned);
 __forceinline void add(int a,int b,int c) { unsigned i=count>>6; if(i>=capacity) FUN_009EDA30(i); volatile Edge* e=(Edge*)pages[i]+(count&63); e->a=a; e->b=b; e->c=c; ++count; }
 __forceinline void add(Face& f) { unsigned i=count>>6; if(i>=capacity) FUN_009F2350(i); ((Face*)pages[i])[count&63]=f; ++count; }
};
class ScaleformObject { char pad[0x14]; PageTable edges; PageTable faces; public: void FUN_009F3660(int,int,int,int); };
// Adds three edges and a face to the page tables.
// FUNCTION: 0x009F3660
void ScaleformObject::FUN_009F3660(int a,int b,int c,int d) {
 Face f(a,b,c,d,edges.count); unsigned v=faces.count*4;
 edges.add(a,b,v); ++v; edges.add(b,c,v); ++v; edges.add(c,a,v); faces.add(f);
}



