struct Context { char pad[0x78]; };
#pragma pack(push,4)
struct Value { unsigned char type; double number; int extra; void FUN_00983480(const Value*); double FUN_00983A20(Context*); void FUN_00983360(); };
#pragma pack(pop)
struct State { char pad[8]; char* object; char padC[12]; Context* context; int count; Value* FUN_00983430(unsigned); bool FUN_00982E20(int); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct GASRectangleObject { void FUN_009A5FE0(void*, Value*); void FUN_009A6040(void*, Value*); };
class GASRectangleProto { public: static void offset(void*); };
// FUNCTION: 0x009A6180
void GASRectangleProto::offset(void* param) {
 State* s = (State*)param;
 if (!s->FUN_00982E20(17)) { ((FUN_00982E40*)s)->Run("Rectangle",0,0); return; }
 struct { Value y,x; } args;
 args.x.type=0; args.y.type=0;
 if (s->count > 0) { args.x.FUN_00983480(s->FUN_00983430(0)); if (s->count > 1) args.y.FUN_00983480(s->FUN_00983430(1)); }
 GASRectangleObject* self = s->object ? (GASRectangleObject*)(s->object-16) : 0;
 Value values[4];
 values[0].type=0; values[1].type=0; values[2].type=0; values[3].type=0;
 self->FUN_009A5FE0((char*)s->context+0x78, values);
 double n = values[0].FUN_00983A20(s->context);
 double n2 = args.x.FUN_00983A20(s->context); int j=3; Value temp; temp.number = n2+n; temp.type=j;
 values[0].FUN_00983480(&temp); if (temp.type>=5) temp.FUN_00983360();
 n = values[1].FUN_00983A20(s->context);
 temp.number = args.y.FUN_00983A20(s->context)+n; temp.type=j;
 values[1].FUN_00983480(&temp); if (temp.type>=5) temp.FUN_00983360();
 self->FUN_009A6040((char*)s->context+0x78, values);
 Value* v = values + 4; int k = j; do { --v; if (v->type>=5) v->FUN_00983360(); } while (--k>=0);
 if (args.y.type>=5) args.y.FUN_00983360();
 if (args.x.type>=5) args.x.FUN_00983360();
}




