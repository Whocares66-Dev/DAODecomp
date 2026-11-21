namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); }
struct UnnamedRecord { bool FUN_00420780(const UnnamedRecord&); };
extern UnnamedRecord DAT_00BF175C;
struct TagFieldOwner { int FUN_0041FC40(const char*); void FUN_0041FDE0(const char*, char*, int); };
struct FeslCallback { void FUN_004213E0(TagFieldOwner*, int); };
struct FUN_00424FC0_Type { char pad[16]; FeslCallback callback; char pad2[20]; int unk28; };
struct Service { virtual void f0(); virtual UnnamedRecord* f1(TagFieldOwner*); };
struct ServiceManager { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual Service* f5(int, TagFieldOwner*); };
struct Logger { void** vtable; };
extern Logger* DAT_00C1D9E8;
#pragma pack(push, 1)
struct Buffer { char first; int a,b,c,d,e,f,g; short h; char last; };
#pragma pack(pop)
struct FUN_00424FC0_Class { char pad[0x18]; int unk18; char pad1[0xc]; ServiceManager* unk28; char pad2[0x33a4]; int unk33D0; FUN_00424FC0_Type* FUN_004209A0(UnnamedRecord*); FUN_00424FC0_Type* FUN_00424A80(char*); bool FUN_00424B90(TagFieldOwner*); };
// Dispatches a transaction to its registered handler.
// FUNCTION: 0x00424B90
bool FUN_00424FC0_Class::FUN_00424B90(TagFieldOwner* field) {
 Service* service = unk28->f5(unk33D0, field);
 if (!service) {
  Buffer buf = {0};
  int txn = field->FUN_0041FC40("TXN");
  if (txn) DirtySDK::TagFieldGetString(txn, (char*)&buf, 32, "");
  else buf.first = 0;
  ((void (__cdecl *)(Logger*, int, const char*, ...))DAT_00C1D9E8->vtable[5])(DAT_00C1D9E8, 0, "Received serviceless TXN: %s\n", (char*)&buf);
  return false;
 }
 UnnamedRecord* record = service->f1(field);
 if (record) {
 FUN_00424FC0_Type* result;
 if (record->FUN_00420780(DAT_00BF175C)) {
  Buffer buf = {0};
  field->FUN_0041FDE0("chunkTxn", (char*)&buf, 32);
  result = FUN_00424A80((char*)&buf);
 } else result = FUN_004209A0(record);
 if (result) {
 ++unk18;
 result->callback.FUN_004213E0(field, result->unk28);
 --unk18;
 return true;
 }
 }
 return false;
}



