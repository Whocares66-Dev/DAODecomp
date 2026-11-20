class Parser {
public:
 int unk0;
 unsigned short *unk4, *unk8, *unkC;
 unsigned int unk10;
 bool unk14;
 void FUN_00987570(void*, void*);
 void FUN_00987300();
 void FUN_009866A0();
 bool FUN_00989470(void*, void*);
};
// Processes the current parser state and advances past the closing delimiter.
// FUNCTION: 0x00989470
bool Parser::FUN_00989470(void* a, void* b) {
 bool result = false;
 if (unk0 == 2) {
  FUN_00987570(a,b);
  result = true;
  if (unk10 == 0x3e) {
   Parser* p = (Parser*)&unk4;
   unk0 = 0x8002;
   p->unk0 = (int)p->unk4;
   if (*(unsigned char*)&p->unk10 && *p->unk4 == 0x26) p->FUN_009866A0();
   else if (p->unk4 < p->unk8) { p->unkC = (unsigned short*)*p->unk4++; }
  } else if (unk10 == 0x2f) unk0 = 6;
  else { unk0 = 7; FUN_00987300(); }
 }
 return result;
}

