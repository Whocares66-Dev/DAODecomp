struct ClockVtable { void* unk0; void* unk4; unsigned (__thiscall *time)(void*); void (__thiscall *begin)(void*); void* unk10; void (__thiscall *end)(void*); };
struct Clock { ClockVtable* vtable; };
extern Clock PTR_PTR_00bf1dd4;
struct LoggerVtable { void* unk0[5]; void (__cdecl *log)(void*, int, const char*, ...); };
struct Logger { LoggerVtable* vtable; };
extern Logger* DAT_00c1d9e8;
struct Service { virtual void unk0(); virtual void idle(unsigned); };
void __fastcall FUN_00428900(void*);
class ServiceHubImpl { public: char pad0[8]; Service* services[16]; char pad48[0x20]; unsigned unk68; void Idle(); };
// FUNCTION: 0x0042D310
void ServiceHubImpl::Idle() {
 PTR_PTR_00bf1dd4.vtable->begin(&PTR_PTR_00bf1dd4);
 unsigned now = PTR_PTR_00bf1dd4.vtable->time(&PTR_PTR_00bf1dd4);
 unsigned elapsed = now - unk68;
 if (elapsed > 10000 && unk68 > 0) DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "ServiceHubImpl::Idle starved - %d ms\n", elapsed);
 unk68 = now;
 FUN_00428900(this);
 Service** p = services; for (int i=16; i; ++p, --i) if (*p) { unsigned t = PTR_PTR_00bf1dd4.vtable->time(&PTR_PTR_00bf1dd4); (*p)->idle(t); }
 PTR_PTR_00bf1dd4.vtable->end(&PTR_PTR_00bf1dd4);
}


