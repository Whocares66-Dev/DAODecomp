namespace Fesl { class Debug { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Print(const char*); static Debug* GetInstance(); }; }
struct ConnData { char pad[0xe0]; int unkE0; char padE4[0x10]; int unkF4; };
struct Callback { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); };
class FUN_00433B10_Class { public: char pad[0x54]; ConnData* unk54; char pad58[0xa4]; bool unkFC, unkFD; void FUN_00433B10(int,int,int,const char*); void FUN_00433C50(int,int,int*); };
// Handles connection state notifications and reports connection errors.
// FUNCTION: 0x00433C50
void FUN_00433B10_Class::FUN_00433C50(int a,int b,int* error) {
 if (a != 0) { if (a == 4 && b == unk54->unkE0) { unkFD = true; (*(Callback**)((char*)this - 8))->v8(); } return; }
 if (unkFC) return;
 if (error) {
 int e = *error; if (e == -205) return;
 int severity = 4; if (e == -201 || e == -203 || e == -202) severity = 2;
 if (b == unk54->unkE0) Fesl::Debug::GetInstance()->Print("FeslConn broken\n");
 else if (b == unk54->unkF4) Fesl::Debug::GetInstance()->Print("TheaterConn broken\n");
 ((FUN_00433B10_Class*)((char*)this - 0x2c))->FUN_00433B10(e,severity,5,""); } else { ((FUN_00433B10_Class*)((char*)this - 0x2c))->FUN_00433B10(-205,4,5,""); }
}

