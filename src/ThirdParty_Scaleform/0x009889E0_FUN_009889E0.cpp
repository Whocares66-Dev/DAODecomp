#include <intrin.h>
struct Parser;
struct ParserState {
 char* current; char* next; char* end; int value; char flag;
 void FUN_00986310();
};
int __stdcall FUN_0090E7B0(char**);
struct Parser {
 int state; ParserState cursor;
 void FUN_00986F40();
 void FUN_00987050();
 void FUN_00987180(void*, void*);
 bool FUN_009889E0(void*, void*);
};
// Parses entries until a value or the end of the input.
// FUNCTION: 0x009889E0
bool Parser::FUN_009889E0(void* volatile a, void* b) {
 if (state == 1) return false;
 if (state == 8) FUN_00987050();
 bool result = false;
 if (state == 7) {
  ParserState* c = &cursor;
  do {
   if (c->current >= c->end) break;
   FUN_00987180(a,b);
   FUN_00986F40();
   if (c->current < c->end) {
    if (cursor.value == 0x3d) {
     char* next = c->next;
     c->current = next;
     if (c->flag && *next == '&') {
      c->FUN_00986310();
     } else {
      _ReadWriteBarrier();
      if (next < c->end) {
      c->value = FUN_0090E7B0(&c->next);
      }
     }
     FUN_00986F40();
     state = 8;
     result = true;
    } else FUN_00987050();
   }
   _ReadWriteBarrier();
  } while (state == 7);
 }
 if (cursor.current >= cursor.end) state = 1;
 return result;
}

