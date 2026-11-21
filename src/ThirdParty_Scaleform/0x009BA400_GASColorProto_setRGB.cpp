struct Q;
struct QTable { void (__thiscall *addref)(Q*); void (__fastcall *release)(Q*, int); };
struct Transform { float v[8]; };
struct Q { void FUN_0096EBB0(const Transform&); virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void update(int); int unk4; QTable* table; char padC[0x1c]; Transform transform; };
struct RefHolder { int* block; Q* obj; __declspec(noalias) Q** FUN_00980F50(Q**); };
struct Value { double FUN_00983A20(void*); };
struct FUN_00982E40 { void Run(int,int,int); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4, unk8; };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: int pad1C[5]; };
class GASColorObject : public GASObject {};
struct Args { int unk0; Value* result; GASObjectInterface* object; int padC[3]; void* env; int count; bool FUN_00982E20(int); Value* FUN_00983430(unsigned); };

class GASColorProto { public: static void setRGB(Args*); };
// FUNCTION: 0x009BA400
void GASColorProto::setRGB(Args* args) {
 if (!args->FUN_00982E20(0x15)) { ((FUN_00982E40*)args)->Run((int)"Color",0,0); return; }
 GASColorObject* obj = static_cast<GASColorObject*>(args->object);
 if (obj) {
  Q* q; { Q* volatile temp; ((RefHolder*)((char*)obj + 0x30))->FUN_00980F50((Q**)&temp); q = temp; }
  if (q) { q->table->addref(q); q->table->release(q,0); }
  if (args->count >= 1 && q) {
   { unsigned rgb = (unsigned)args->FUN_00983430(0)->FUN_00983A20(args->env);
   Transform t = q->transform;
   t.v[0] = t.v[2] = t.v[4] = 0;
   t.v[1] = (float)((rgb >> 16) & 255);
   t.v[3] = (float)((rgb >> 8) & 255);
   t.v[5] = (float)(rgb & 255);
   q->FUN_0096EBB0(t);
   q->update(0); }
   q->table->release(q,0);
   return;
  }
  if (q) q->table->release(q,0);
 }
}



