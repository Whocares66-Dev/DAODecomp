void FUN_0090A580();
void FUN_0090A810();
void FUN_0090AD80();
// Initializes the buffer and retains its reference.
// FUNCTION: 0x0090AE50
void** __fastcall FUN_0090AE50(void** self, void*, void** ref) {
 self[5] = 0;
 if (ref) ((void (__thiscall *)(void*))((void**)ref[2])[0])(ref);
 if (self[5]) ((void (__fastcall *)(void*, int))((void**)((void**)self[5])[2])[1])(self[5], 0);
 self[5] = ref;
 self[2] = (void*)FUN_0090A580;
 self[3] = (void*)FUN_0090A810;
 self[4] = (void*)FUN_0090AD80;
 self[0] = self + 6;
 self[1] = (void*)0x1000;
 return self;
}

