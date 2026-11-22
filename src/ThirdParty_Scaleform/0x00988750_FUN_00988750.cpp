unsigned int __stdcall FUN_0090E7B0(const char**);
struct StreamCursor {
 const char* current; const char* next; const char* end; unsigned int ch; bool entities;
 void FUN_00986310(); void Advance();
 __forceinline bool AtEnd() const { return current>=end; }
 __forceinline void step() { current=next; if (entities && *next=='&') FUN_00986310(); else if(next<end) ch=FUN_0090E7B0(&next); }
};
struct Parser { unsigned int state; StreamCursor cursor; void FUN_00986ED0(); void FUN_00986FA0(); void FUN_00987050(); unsigned int FUN_00988750(); __forceinline void skip(); };
__forceinline void Parser::skip() {
 switch(state) {
 case 2: FUN_00986ED0();
 case 7: case 8: while(state==7 || state==8) FUN_00987050();
 case 9: if(cursor.ch!='>') return; cursor.Advance(); state=0x8002; return;
 case 3: while(!cursor.AtEnd() && cursor.ch!='<') cursor.step(); state=0x8003; return;
 case 4: while(!cursor.AtEnd() && cursor.ch!='>') cursor.step(); if(cursor.ch=='>') {cursor.Advance(); state=0x8004;} else state=1; return;
 default: break;
 }
}

// Advances the parser to its next state.
// FUNCTION: 0x00988750
unsigned int Parser::FUN_00988750() {
 if(state==1) return 1;
 if(!(state & 0x8000)) skip();
 if(state==1) return 1;
 scan: unsigned int result=0;
 while(!cursor.AtEnd() && result==0) {
 switch(cursor.ch) {
 case 0: result=1; break;
 case '<': cursor.step(); if(cursor.ch=='!') FUN_00986FA0(); else if(cursor.ch=='/') {cursor.Advance(); result=4;} else result=2; break;
 case '/': if(state==9 || state==6) { cursor.step(); if(cursor.ch!='>') result=1; else {cursor.step(); result=0x8005;} } else result=3; break;
 default: result=3; break;
 }
 }
 if(result==0) state=0x8000; else state=result; return state;
}


