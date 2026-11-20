struct GFxLog; struct GFxLogVtable { void* unused; void (__fastcall *Release)(GFxLog*, int); }; struct GFxLog { int unk0, unk4; GFxLogVtable* vtable; char pad[0x10]; };
struct GFxSharedState { virtual void a(); virtual void b(); virtual void c(); virtual GFxLog* GetLog(int); };
struct GFxLabelLookup { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual bool Find(const char*, int*, int); };
struct GFxMovieDef { char pad[0x10]; GFxLabelLookup* lookup; };
struct GFxMovieImpl { char pad[0x1c]; GFxMovieDef* def; };
void FUN_0094F110(void*, const char*, ...);
struct GFxMovieRoot {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void GotoFrame(int);
 char pad[0xc]; GFxSharedState state; char pad2[0x10]; int unk24; GFxMovieImpl* unk28;
 bool FUN_009509E0(const char*, int);
};
// Finds a labeled frame and seeks to it, or logs an unknown label.
// FUNCTION: 0x009509E0
bool GFxMovieRoot::FUN_009509E0(const char* label, int offset) {
 if (!unk24) return false;
 int frame = -1;
 if (unk28->def->lookup->Find(label, &frame, 0)) {
   GotoFrame(frame + offset);
   return true;
 }
 GFxLog* first = state.GetLog(4);
 if (first) {
   first->vtable->Release(first, 0);
   GFxLog* log = state.GetLog(4);
   FUN_0094F110((char*)log + 0x14, "Error: MovieImpl::GotoLabeledFrame('%s') unknown label\n", label);
   if (log) log->vtable->Release(log, 0);
 }
 return false;
}

