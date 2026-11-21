struct Q;
struct QTable { void (__thiscall *addref)(Q*); void (__fastcall *release)(Q*, int); };
struct Transform { float v[8]; };
struct Q { int unk0, unk4; QTable* table; char padC[0x1c]; Transform transform; };
struct RefHolder { int* block; Q* obj; __declspec(noalias) Q** FUN_00980F50(Q**); };
struct Value { unsigned char type; char pad[3]; unsigned value; void FUN_00983360(); };
struct FUN_00982E40 { void Run(int, int, int); };

class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4, unk8; };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: int pad1C[5]; };
class GASColorObject : public GASObject {};
struct Args { int unk0; Value* result; GASObjectInterface* object; bool FUN_00982E20(int); };
class GASColorProto { public: static void getRGB(Args*); };
// FUNCTION: 0x009BA550
void GASColorProto::getRGB(Args* args) {
 if (!args->FUN_00982E20(0x15)) { ((FUN_00982E40*)args)->Run((int)"Color", 0, 0); return; }
 GASColorObject* obj = static_cast<GASColorObject*>(args->object);
 if (obj) {
  Q* q; { Q* volatile temp; ((RefHolder*)((char*)obj + 0x30))->FUN_00980F50((Q**)&temp); q = temp; }
  if (q) {
   q->table->addref(q);
   q->table->release(q, 0);
   Transform t = q->transform;
   unsigned rgb = (((unsigned)t.v[1] & 255) << 16) | (((unsigned)t.v[3] & 255) << 8) | ((unsigned)t.v[5] & 255);
   Value* result = args->result;
   if (result->type >= 5) result->FUN_00983360();
   result->value = rgb;
   result->type = 4;
   q->table->release(q, 0);
  }
 }
}



