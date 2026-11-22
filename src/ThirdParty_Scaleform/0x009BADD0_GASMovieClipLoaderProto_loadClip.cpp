class RefObj { public: char* text; int a,b,refs; void FUN_009802B0(); };
class GASEnvironment;
class GASValue { public: unsigned char type; char pad[3]; unsigned char value; void FUN_00983360(); int* FUN_00983980(int*, GASEnvironment*, int) const; };
class RefThingCtor { public: int FUN_00982CA0(char*); };
class Clip;
struct ClipVtable { void (__thiscall *addref)(Clip*); void (__fastcall *release)(Clip*, void*); };
class Clip { public: int pad[2]; ClipVtable* vtable; };
class GASEnvironment { public: char pad[0x74]; void* version; Clip* FUN_00934930(int*, int); };
class GASObjectInterface { public: virtual void vf0(); virtual void vf1(); virtual int GetKind(); };
template<class T> struct GPtr {
 T* p;
 __forceinline GPtr() throw() : p(0) {}
 __forceinline GPtr& operator=(T* q) throw() { if(q) q->vtable->addref(q); if(p) p->vtable->release(p,0); p=q; return *this; }
};
class GASMovieClipLoader {};
class State { public: int pad0; GASValue* result; GASObjectInterface* object; int pad[3]; GASEnvironment* env; int nargs; char* FUN_00983430(unsigned); };
class Loader { public: void FUN_00955770(Clip*, const char*, int, GASMovieClipLoader*); void FUN_00955550(const char*, const char*, GASEnvironment*, int, GASMovieClipLoader*); };
Loader* __fastcall FUN_00930D10(GASEnvironment*);
unsigned __fastcall FUN_0097B170(void*);
long __cdecl FUN_0094D430(char*, char**, bool);
class GASMovieClipLoaderProto { public: static void loadClip(State*); };
// FUNCTION: 0x009BADD0
void GASMovieClipLoaderProto::loadClip(State* state) {
 GASValue* result=state->result; result->FUN_00983360(); result->type=2; result->value=0;
 if(state->nargs>=2) {
  GASMovieClipLoader* loader=0;
  if(state->object->GetKind()==0x19) loader=state->object ? (GASMovieClipLoader*)((char*)state->object-0x10) : 0;
  RefObj* name;
  ((GASValue*)state->FUN_00983430(0))->FUN_00983980((int*)&name,state->env,-1);
  GPtr<Clip> holder;
  Clip*& clip=holder.p;
  if(*state->FUN_00983430(1)==7) {
   holder=(Clip*)((RefThingCtor*)state->FUN_00983430(1))->FUN_00982CA0((char*)state->env);

  } else {
   RefObj* temp;
   holder=state->env->FUN_00934930(((GASValue*)state->FUN_00983430(1))->FUN_00983980((int*)&temp,state->env,-1),0);

   RefObj* obj=temp; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
  }
  if(clip) { const char* text=name->text; FUN_00930D10(state->env)->FUN_00955770(clip,text,0,loader); }
  else {
   struct { bool sensitive; char* end; RefObj* temp; } locals;
   locals.end=""; locals.sensitive=FUN_0097B170(state->env->version)>6;
   const char* numericText=(*(RefObj**)((GASValue*)state->FUN_00983430(1))->FUN_00983980((int*)&locals.temp,state->env,-1))->text;
   int n=FUN_0094D430((char*)numericText,&locals.end,locals.sensitive);
   RefObj* obj=locals.temp; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
   if(n==-1) { RefObj* obj=name; --obj->refs; if(!obj->refs) obj->FUN_009802B0(); return; }
   const char* text=name->text;
   const char* target=(*(RefObj**)((GASValue*)state->FUN_00983430(1))->FUN_00983980((int*)&locals.temp,state->env,-1))->text;
   FUN_00930D10(state->env)->FUN_00955550(target,text,state->env,0,loader);
   obj=locals.temp; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
  }
  result=state->result; result->FUN_00983360(); result->type=2; result->value=1;
  if(clip) clip->vtable->release(clip,0);
  RefObj* obj=name; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
 }
}


