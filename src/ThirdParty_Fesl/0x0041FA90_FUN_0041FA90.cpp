extern "C" int __cdecl printf(const char*, ...);
struct FeslAllocator {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void* f1c(unsigned, int);
};
struct FeslConfig {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual unsigned f30();
};
struct FeslService {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual FeslConfig* f14();
};
extern FeslAllocator* DAT_00C1D9E0;
extern FeslService* DAT_00C1DA08;
struct Node { unsigned size; int unk04; int unk08; char data[1]; };
struct FeslBuffer { int pad[3]; char* unk0C; unsigned unk10; int unk14; int pad18[6]; Node* unk30; Node* unk34; int unk38; char unk3C; };
// Initializes a buffer using the configured FESL allocator.
// FUNCTION: 0x0041FA90
void __fastcall FUN_0041FA90(FeslBuffer* self, void*, unsigned size) {
 if (!size) size = DAT_00C1DA08->f14()->f30();
 self->unk10 = size;
 self->unk14 = 0;
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 self->unk30 = (Node*)DAT_00C1D9E0->f1c(self->unk10 + 12, 3);
 self->unk34 = self->unk30;
 self->unk30->unk08 = 0;
 self->unk30->size = self->unk10;
 self->unk30->unk04 = 0;
 self->unk0C = self->unk30->data;
 self->unk38 = 1;
 self->unk3C = 1;
 if (self->unk0C) *self->unk0C = 0;
}
