#include <intrin.h>
int __cdecl iswalnum(unsigned int);
unsigned int __stdcall FUN_0090E7B0(char**);
struct StreamCursor {
 char* cur; char* buf; char* end; unsigned int result; bool flag;
 void FUN_00986310(); void Advance();
 __forceinline void step() { cur=buf; if(flag && *buf=='&') FUN_00986310(); else if(buf<end) result=FUN_0090E7B0(&buf); }
 __forceinline unsigned int GetChar() const { return result; }
 __forceinline bool AtEnd() const { return cur>=end; }
};
struct Parser { int state; StreamCursor cursor; void FUN_00986F40(); void FUN_00987050(); };
// Parses an attribute name and quoted value.
// FUNCTION: 0x00987050
void Parser::FUN_00987050() {
 if(state==7) {
  FUN_00986F40();
  while(!cursor.AtEnd()) {
   if(!iswalnum(cursor.GetChar()) || cursor.GetChar()=='=') break;
   cursor.step();
  }
  if(!cursor.AtEnd()) {
   if(cursor.GetChar()=='=') {cursor.Advance(); FUN_00986F40(); state=8;}
   else {if(cursor.GetChar()=='/' || cursor.GetChar()=='>') goto done; state=1; return;}
  } else {state=1; return;}
 } else if(state!=8) goto finish;
 {
 unsigned int quote=cursor.GetChar();
 if(quote=='"' || quote=='\'') {
  do {cursor.step();} while(!cursor.AtEnd() && cursor.GetChar()!=quote);
  if(!cursor.AtEnd()) {cursor.Advance(); FUN_00986F40(); if(cursor.GetChar()=='>' || cursor.GetChar()=='/') goto done; state=7; return;}
 }
 }
error:
 state=1; return;
done:
 state=9;
finish: _ReadWriteBarrier();
}
