extern unsigned short DAT_00BF1480;
class FeslObject {
public:
 virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
 virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
 virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
 virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
 virtual void v40(); virtual void v44(); virtual void v48(int,int); virtual void v4C();
 virtual void v50(int,int,int); virtual void v54(); virtual void v58(int,int,int); virtual void v5C(); virtual void v60(int,int,int);
 int unk04; int unk08; unsigned short unk0C, unk0E; int unk10, unk14; int pad18[11]; int unk44, unk48;
 void FUN_0041F070();
};
// Initializes defaults and configures four virtual settings.
// FUNCTION: 0x0041F070
void FeslObject::FUN_0041F070() { FeslObject* __restrict self = this;
 self->unk04 = 0; self->unk0E = DAT_00BF1480; self->unk48 = 0; self->unk44 = 1; self->unk08 = 10000; self->unk14 = 32; self->unk10 = 60;
 v50(16,32,128); v58(8,32,128); v60(8,32,128); v48(32,32); self->unk0C = 10000;
}

