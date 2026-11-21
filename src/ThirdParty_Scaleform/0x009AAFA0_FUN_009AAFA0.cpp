struct Token { int type, start, length; };
template<class T> struct GArrayDataBase { T* data; unsigned size, capacity; void FUN_009A9BA0(unsigned); __forceinline void Append(const T& item) { unsigned n=size+1; FUN_009A9BA0(n); data[n-1]=item; } };
struct Lexer { int start, end, type, a, b, line, col, c, d; Token FUN_009A8AC0(); };
struct Handler { virtual void f0(); virtual void f1(void*, int); virtual void f2(int); virtual void f3(Token*, GArrayDataBase<Token>*, int); };
struct Parser { Token first, second; GArrayDataBase<Token> tokens; char flag24, flag25; int line, col; char FUN_009AAFA0(int, int, Handler*, int); };
// Parses tokens and reports them to a handler.
// FUNCTION: 0x009AAFA0
char Parser::FUN_009AAFA0(int start, int size, Handler* handler, int arg) {
 Lexer lex; lex.start=start; lex.end=start+size; lex.type=11; lex.a=0; lex.b=0; lex.line=1; lex.col=1; lex.c=0; lex.d=0;
 bool pending=false; int state; Token t;
reset: state=0;
 while(state!=4) {
  t=lex.FUN_009A8AC0();
  if(t.type==10) state=3;
  switch(state) {
  case 0:
   switch(t.type) {
   case 0:
    if(!flag24) {
     first=t; t=lex.FUN_009A8AC0();
     if(t.type==9) { first.length+=t.length; flag24=1; break; }
     pending=true;
    } else first.length+=t.length;
    handler->f1(this,arg);
    if(!pending) t=lex.FUN_009A8AC0(); else pending=false;
    if(t.type==2) t=lex.FUN_009A8AC0();
    switch(t.type) {
    case 5: flag24=0; goto reset;
    case 6: state=1; flag24=0; break;
    default: state=4; break;
    }
    break;
   case 2: if(flag24) state=4; break;
   default: state=4; break;
   }
   break;
  case 1:
   switch(t.type) {
   case 0:
    second=t; t=lex.FUN_009A8AC0();
    if(t.type==2) t=lex.FUN_009A8AC0();
    state=t.type==9?2:4;
    break;
   case 2: break;
   case 7: handler->f2(arg); state=0; break;
   default: state=4; break;
   }
   break;
  case 2:
   switch(t.type) {
   case 7: handler->f3(&second,&tokens,arg); handler->f2(arg); flag25=0; state=0; break;
   case 8: handler->f3(&second,&tokens,arg); flag25=0; state=1; break;
   default:
    if(!flag25) {
     tokens.FUN_009A9BA0(0); flag25=1;
     if(t.type==2) t=lex.FUN_009A8AC0();
     line=lex.line; col=lex.col;
    }
    tokens.Append(t);
    break;
   }
   break;
  default: goto done;
  }
 }
done: return state==3;
}

