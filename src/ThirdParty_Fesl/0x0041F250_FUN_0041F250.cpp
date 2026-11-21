struct LogVTable { void* a; void* b; void* c; void* d; void (__thiscall *header)(void*, const char*); void (__cdecl *print)(void*, int, const char*, ...); };
struct Log { LogVTable* vtable; };
extern Log* DAT_00c1d9e8;
struct GameManagerParameters {
 virtual void vf00(); virtual bool vf04(); virtual void vf08(); virtual bool vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual bool vf1c();
 int unk04, unk08; unsigned short unk0c, unk0e; int unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c, unk40, unk44, unk48;
};
// Prints the game manager parameters to the logger.
// FUNCTION: 0x0041F250
void __fastcall FUN_0041F250(GameManagerParameters* p) {
 Log* log = DAT_00c1d9e8;
 log->vtable->header(log, "  GameManagerParameters:\n");
 log->vtable->print(log,0,"\tgameListenPort %d\n",p->unk0c);
 log->vtable->print(log,0,"\tLanBroadcastPort %d\n",p->unk0e);
 log->vtable->print(log,0,"\tGameNetworkTimeoutMS %d\n",p->unk08);
 log->vtable->print(log,0,"\tGameReservationTimeoutSecs %d\n",p->unk10);
 log->vtable->print(log,0,"\tMaxGamePlayers %d\n",p->unk14);
 log->vtable->print(log,0,"\tTunneling Disabled: %s\n",p->vf04() ? "YES" : "NO");
 log->vtable->print(log,0,"\tUnsafe GamePacket Delivery Enabled: %s\n",p->vf0c() ? "YES" : "NO");
 log->vtable->print(log,0,"\tUnsecure Channel Enabled: %s\n",p->vf1c() ? "YES" : "NO");
 const char* s;
 switch(p->unk44) {case 0:s="GAMEMANAGER_DEMANGLER_TYPE_NONE";break;case 1:s="GAMEMANAGER_DEMANGLER_TYPE_SIMPLE";break;default:s="SDK ERROR: unknown type";}
 log->vtable->print(log,0,"\tDemanglerType: %s\n",s);
 switch(p->unk48) {case 0:s="XBOX_360_DEDICATED_SERVER_TYPE_NONE";break;case 2:s="XBOX_360_DEDICATED_SERVER_TYPE_SG";break;case 1:s="XBOX_360_DEDICATED_SERVER_TYPE_UNSECURE";break;case 3:s="XBOX_360_DEDICATED_SERVER_TYPE_XLSP";break;default:s="SDK ERROR: unknown type";}
 log->vtable->print(log,0,"\t360DedicatedServerType: %s\n",s);
 log->vtable->print(log,0,"\tNetworkQueueIncomingLength %d\n",p->unk18);
 log->vtable->print(log,0,"\tNetworkQueueOutgoingLength %d\n",p->unk1c);
 log->vtable->print(log,0,"\tGameBaseAttribs: maxAttribCount: %d,  maxKeyLen: %d,  maxValueLen: %d\n",p->unk28,p->unk20,p->unk24);
 log->vtable->print(log,0,"\tGameDetailedAttribs: maxAttribCount: %d,  maxKeyLen: %d,  maxValueLen: %d\n",p->unk34,p->unk2c,p->unk30);
 log->vtable->print(log,0,"\tPlayerAttribs: maxAttribCount: %d,  maxKeyLen: %d,  maxValueLen: %d\n",p->unk40,p->unk38,p->unk3c);
}

