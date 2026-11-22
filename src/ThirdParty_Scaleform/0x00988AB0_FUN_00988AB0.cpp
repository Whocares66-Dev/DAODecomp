unsigned int __stdcall FUN_0090E7B0(char**);
struct ParserState {
 char* current; char* next; char* end; unsigned int character; bool entities;
 void FUN_00986310();
 __forceinline void Advance() {
  current = next;
  if (entities && *next == '&') FUN_00986310();
  else if (next < end) character = FUN_0090E7B0(&next);
 }
};
struct Buffer {
 int unk0; ParserState state; char* data; unsigned int capacity; unsigned int used;
 void Append(const void*, unsigned int);
 void Write(unsigned int);
};
struct Parser : Buffer {
 void FUN_00986F40();
 bool FUN_00988AB0(char**, unsigned int*);
};
// Reads a quoted attribute value, expanding entity references.
// FUNCTION: 0x00988AB0
bool Parser::FUN_00988AB0(char** out, unsigned int* length) {
 bool result = false;
 if (unk0 == 8) {
  unsigned int quote = state.character;
  if (quote == '"' || quote == '\'') {
   ParserState* s = &state;
   s->Advance();
   *out = s->current;
   *length = 0;
   bool old = s->entities;
   bool expanded = false;
   s->entities = true;
   if (!old && *s->current == '&') s->FUN_00986310();
   if (s->current < s->end) do {
    if (state.character == quote) break;
    if (s->entities && *s->current == '&') {
     if (!expanded) { used = 0; Append(*out, *length); expanded = true; }
     Write(state.character);
    } else if (expanded) Append(state.current, s->next - s->current);
    else *length += s->next - s->current;
    state.Advance();
   } while (state.current < s->end);
   state.entities = false;
   if (expanded) { *out = data; *length = used; }
   if (state.current >= s->end) unk0 = 1;
   else {
    result = true;
    state.Advance();
    FUN_00986F40();
    if (state.character == '>' || state.character == '/') unk0 = 9;
    else unk0 = 7;
   }
  } else unk0 = 1;
 }
 if (state.current >= state.end) unk0 = 1;
 return result;
}



