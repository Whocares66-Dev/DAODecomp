struct Point { float x,y; };
struct Params { int pad[7]; float a,b; int pad24[2]; float c,d; unsigned char f34,f35,f36,f37,f38; };
struct Shape { float pad0[2]; float x08,y0c,x10,y14,x18,y1c; float pad20[6]; float x38,y3c,x40,y44,x48,y4c; float pad50[14]; float x88,y8c,x90,y94,c98,c9c; char pada0[55]; unsigned char d7,d8,d9,da; };
struct Triangle { unsigned a,b,c; };
struct PageTable { unsigned count, capacity; int pad; Triangle** pages; void FUN_009EDA30(unsigned); };
__forceinline void Append(PageTable* p, Triangle e) {
 unsigned index=p->count>>6;
 if(index>=p->capacity) p->FUN_009EDA30(index);
 p->pages[index][p->count&63]=e;
 ++p->count;
}
struct FUN_009EDAA0_Type {
 int pad0[4]; unsigned unk10,unk14; int pad18[16]; PageTable table; int pad68; unsigned unk6c,unk70,unk74,unk78;
 unsigned Add(float,float,unsigned);
 void FUN_009EDB10(unsigned,unsigned,unsigned);
 void FUN_009EE710(Point*,Params*,Shape*);
 void FUN_009EF150(Point*,Params*,Shape*,int);
 void FUN_009F0020(Point*,Params*,Shape*,int);
};
// Generates vertices and triangles for a shape segment.
// FUNCTION: 0x009F0020
void FUN_009EDAA0_Type::FUN_009F0020(Point* p, Params* q, Shape* s, int mode) {
 unsigned char flag = s->da | s->d9;
 float x1,y1,x2,y2, ax,ay,bx,by;
 if (s->d7) {
  x1=s->x88; y1=s->y8c;
  ax=(x1-p->x)*q->a+p->x; ay=(y1-p->y)*q->a+p->y;
  if (s->c98 > q->c && mode >= 0) { switch (mode) { case 0: case 1: FUN_009EF150(p,q,s,mode); return; case 2: FUN_009EE710(p,q,s); return; } }
  x2 = flag ? s->x38+p->x : s->x90; y2 = flag ? s->y3c+p->y : s->y94;
  bx=(x2-p->x)*q->b+p->x; by=(y2-p->y)*q->b+p->y;
 } else {
  x2=s->x90; y2=s->y94;
  bx=(x2-p->x)*q->b+p->x; by=(y2-p->y)*q->b+p->y;
  if (s->c9c > q->d && mode >= 0) { switch (mode) { case 0: case 1: FUN_009EF150(p,q,s,mode); return; case 2: FUN_009EE710(p,q,s); return; } }
  x1 = flag ? p->x-s->x08 : s->x88; y1 = flag ? p->y-s->y0c : s->y8c;
  ax=(x1-p->x)*q->a+p->x; ay=(y1-p->y)*q->a+p->y;
 }
 unsigned v1=Add(ax,ay,unk10), v2;
 if(q->f36) v2=Add(x1,y1,-1); else v2=v1;
 unsigned v3;
 if(q->f38) v3=Add(bx,by,unk14); else v3=v1;
 unsigned v4;
 if(q->f37) v4=Add(x2,y2,-1); else v4=v3;
 if(q->f34 || q->f35) {
  Triangle t1={unk6c,v3,v1}; Append(&table,t1);
  Triangle t2={unk6c,unk70,v3}; Append(&table,t2);
 }
 if(q->f36) { FUN_009EDB10(unk74,unk6c,v1); FUN_009EDB10(unk74,v1,v2); }
 if(q->f37) { FUN_009EDB10(unk70,v4,v3); FUN_009EDB10(unk70,unk78,v4); }
 unk6c=v1; unk74=v2; unk70=v3; unk78=v4;
 if(flag) {
  if(s->d7) { unk70=Add(s->x40+p->x,s->y44+p->y,unk14); unk78=q->f37 ? Add(s->x48+p->x,s->y4c+p->y,-1) : v3; }
  else { unk6c=Add(p->x-s->x10,p->y-s->y14,unk10); unk74=q->f36 ? Add(p->x-s->x18,p->y-s->y1c,-1) : v1; }
 }
}

