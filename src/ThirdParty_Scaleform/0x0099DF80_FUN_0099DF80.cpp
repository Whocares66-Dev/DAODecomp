struct Node { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual char* f14(); char pad[0x18]; unsigned unk1C; };
struct Container { char pad[0xc]; Node* unkC; };
struct Text { unsigned flags; int pad[2]; char text[1]; };
struct Data { char pad[8]; unsigned unk8; Text* unkC; char pad10[4]; Container* unk14; };
struct Arg { char* text; unsigned flags; };
int __stdcall FUN_0090F000(char*, char*);
struct Wrapper { Data* data; int FUN_0099DF80(Arg*); };
// Compares the requested flags and text with the wrapped data.
// FUNCTION: 0x0099DF80
int Wrapper::FUN_0099DF80(Arg* arg) {
 Data* p = data;
 unsigned flags = arg->flags;
 if (((((flags & 0x300) ? 0x300 : 0) | (flags & 0x10) | 3) & (p->unk14->unkC->unk1C | p->unk8)) == (flags & 0x313)) {
  char* text;
  if ((p->unkC->flags & 0x7fffffff) == 0) text = p->unk14->unkC->f14();
  else text = p->unkC->text;
  if (FUN_0090F000(text, arg->text) == 0) return 1;
 }
 return 0;
}
