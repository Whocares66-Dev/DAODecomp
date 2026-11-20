struct FeslPacket { void FUN_00424580(const char*, int); };
typedef void (__thiscall *VirtualCall)(void*, FeslPacket*, int,int,int,int,int,int,int,int);
// Forwards arguments to a virtual function and records the LID and GID.
// FUNCTION: 0x00429160
void __fastcall FUN_00429160(void* self, void*, FeslPacket* p, int lid, int gid, int a, int b, int c, int d, int e, int f, int g, int h) {
    (*(VirtualCall**)self)[39](self,p,a,b,c,d,e,f,g,h);
    p->FUN_00424580("LID", lid);
    p->FUN_00424580("GID", gid);
}
