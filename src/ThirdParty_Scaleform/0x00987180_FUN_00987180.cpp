int __cdecl _iswspace(unsigned int);
int __stdcall FUN_0090E7B0(char**);
struct State {
 char* current; char* next; char* end; int value; bool entities;
 void FUN_00986310();
};
struct Buffer {
 int unk0; State state; char* data; unsigned int capacity; unsigned int used;
 void Append(const void*, unsigned int);
 void Write(unsigned int);
 void FUN_00987180(char**, unsigned int*);
};
// Reads an unquoted token, expanding entities into the buffer when needed.
// FUNCTION: 0x00987180
void Buffer::FUN_00987180(char** out, unsigned int* length) {
 State* s = &state;
 *out = s->current;
 *length = 0;
 bool expanded = false;
 if (s->current < s->end) {
  do {
   int c = state.value;
   if (c == '=' || c == '>' || c == '<' || c == '/' || _iswspace(c)) break;
   if (s->entities && *s->current == '&') {
    if (!expanded) { used = 0; Append(*out, *length); expanded = true; }
    Write(state.value);
   } else {
    if (expanded) Append(state.current, s->next - s->current);
    else *length += s->next - s->current;
   }
   s->current = s->next;
   if (s->entities && *s->next == '&') s->FUN_00986310();
   else if (s->next < s->end) s->value = FUN_0090E7B0(&s->next);
  } while (s->current < s->end);
  if (expanded) { *out = data; *length = used; }
 }
}


