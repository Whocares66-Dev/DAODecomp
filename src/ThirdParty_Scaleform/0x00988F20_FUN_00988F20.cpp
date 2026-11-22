struct FUN_00986CD0 { void Update(); };
struct ParserInput {
 const unsigned short *current, *next, *end;
 unsigned int character;
 bool entities;
 void FUN_009866A0();
 __forceinline bool hasMore() const { return current < end; }
 __forceinline void advance() { current = next; if (entities && *next == '&') FUN_009866A0(); else if (next < end) character = *next++; }
};
struct State { void FUN_00987360(); };
struct Parser {
 unsigned int type;
 ParserInput input;
 void FUN_00987290();
 void FUN_00987410();
 __forceinline void finishPrevious();
 unsigned int FUN_00988F20();
};
__forceinline void Parser::finishPrevious() {
 if (!(type & 0x8000)) {
  switch (type) {
  case 2: FUN_00987290();
  case 7: case 8:
   while (type == 7 || type == 8) FUN_00987410();
  case 9:
   if (input.character == '>') { ((FUN_00986CD0*)&input)->Update(); type = 0x8002; }
   break;
  case 3:
   if (input.hasMore()) do { if (input.character == '<') break; input.advance(); } while (input.hasMore());
   type = 0x8003; break;
  case 4:
   if (input.hasMore()) do { if (input.character == '>') break; input.advance(); } while (input.hasMore());
   if (input.character == '>') { ((FUN_00986CD0*)&input)->Update(); type = 0x8004; }
   else type = 1;
   break;
  }
 }
}
// Advances the parser to its next state.
// FUNCTION: 0x00988F20
unsigned int Parser::FUN_00988F20() {
 if (type == 1) return 1;
 finishPrevious();
 if (type == 1) return 1;
 ParserInput* p = &input;
 unsigned int result = 0;
 if (input.hasMore()) do {
  if (result) break;
  switch (input.character) {
  case 0: result = 1; break;
  case '<':
   p->advance();
   if (input.character == '!') ((State*)this)->FUN_00987360();
   else if (input.character == '/') { ((FUN_00986CD0*)p)->Update(); result = 4; }
   else result = 2;
   break;
  case '/':
   if (type == 9 || type == 6) {
    p->advance();
    if (input.character != '>') result = 1;
    else { p->advance(); result = 0x8005; }
   } else result = 3;
   break;
  default: result = 3; break;
  }
 } while (input.hasMore());
 if (!result) type = 0x8000;
 else type = result;
 return type;
}

