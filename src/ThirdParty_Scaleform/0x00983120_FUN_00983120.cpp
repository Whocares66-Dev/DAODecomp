struct State { int a,b,c; };
void __fastcall FUN_00980BF0(State*) throw();
struct Log;
struct Object;
struct Value { unsigned int tagword; int data; int rest[2]; void FUN_00983360() throw(); int FUN_00983120(Log*); State FUN_00982D40(Log*); };
struct Dispatch { void (__fastcall *acquire)(void*); void (__fastcall *release)(void*, int); };
struct Context { char pad[8]; Dispatch* table; char padC[0x60]; int unk6C; };
struct Log { char pad[0x74]; Context* context; };
bool __fastcall FUN_00983070(Value*, void*, Log*, int, Value*);
// Resolves a value to its associated object.
// FUNCTION: 0x00983120
int Value::FUN_00983120(Log* log) {
 switch(*(unsigned char*)&tagword) {
 case 6: return data;
 case 8: if (data) return data; break;
 case 11: { State state = FUN_00982D40(log); int result=state.a; FUN_00980BF0(&state); if(result) return result; break; }
 case 9: if (*(unsigned char*)&tagword == 9 && log->context) { Context* p=log->context; p->table->acquire(p); Value value; *(unsigned char*)&value.tagword=0; if(FUN_00983070(this,(void*)&p->unk6C,log,(int)&p->unk6C,&value)) { int result=value.FUN_00983120(log); if(*(unsigned char*)&value.tagword>=5) value.FUN_00983360(); p->table->release(p,0); return result; } if(*(unsigned char*)&value.tagword>=5) value.FUN_00983360(); p->table->release(p,0); } break;
 }
 return 0;
}


