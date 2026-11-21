struct Result { float x,y; float a,b; unsigned char c; };
struct Stream { unsigned unk0; unsigned pos,end; int x,y; int unk14[4]; float scale; void FUN_00945AF0(Result*, bool); };
struct Input;
struct State { int data[10]; State* FUN_00946AB0(Input*); };
State* __fastcall FUN_00946AB0(State*, void*, Input*);
void __fastcall FUN_00947120(unsigned*);
struct InputRecord;
struct ScaleformObject { unsigned unk0; unsigned* ptr; char pad[0x10]; unsigned pos,end; char pad2[4]; void FUN_00946CB0(InputRecord*); void FUN_00946C10(float*,float*,unsigned*); };
struct GFxShapeNoStyles; struct GFxPathData;
template<class A, class B> struct GFxVirtualPathIterator { char pad[0x10]; ScaleformObject input; Stream stream; unsigned state; float x,y; float a,b; unsigned c; int FUN_00947750(unsigned*); };
// Copies the current path result and advances the iterator.
// FUNCTION: 0x00947750
template<> int GFxVirtualPathIterator<GFxShapeNoStyles,GFxPathData>::FUN_00947750(unsigned* out) {
 struct Output { unsigned state; float x,y,a,b; unsigned c; }; *(Output*)out=*(Output*)&state;
 struct Locals { Result r; State s; } local;
 
 switch(state) {
 case 0: case 3: { Stream* path=&stream;
  if(path->pos >= path->end) { state=2; input.FUN_00946CB0((InputRecord*)path); }
  else { path->FUN_00945AF0(&local.r,false); x=local.r.x; state=3; y=local.r.y; *(unsigned char*)&c=local.r.c; a=local.r.a; b=local.r.b; }
  break; }
 case 2: { ScaleformObject* reader=&input;
  if(reader->pos >= reader->end) { state=4; break; }
  if(!(*input.ptr & 7)) FUN_00947120((unsigned*)reader);
  state=0; reader->FUN_00946C10(&a,&b,&c);
  State* src=local.s.FUN_00946AB0((Input*)reader); Stream* path=&stream; *path=*(Stream*)src;
  x=(float)path->x*path->scale; y=(float)path->y*path->scale;
  break; }
 }
 return out[0]!=4;
}






