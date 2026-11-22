int __cdecl _iswspace(unsigned int);
unsigned int __stdcall FUN_0090E7B0(char**);
struct Buffer { void Append(const void*, unsigned int); void Write(unsigned int); };
struct ParserState { char* current; char* next; char* end; unsigned int character; bool entities; void FUN_00986310(); };
struct Parser {
 int status; ParserState state; char* data; unsigned int capacity, used; bool whitespace;
 void FUN_00986F40();
 bool FUN_00988D80(char**, unsigned int*);
};
// Reads character data until the next markup delimiter.
// FUNCTION: 0x00988D80
bool Parser::FUN_00988D80(char** out, unsigned int* length) {
 if (status == 3) {
  ParserState* s = &state;
  *out = s->current; *length = 0;
  bool old = s->entities; bool copied = false; s->entities = true;
  if (!old && *s->current == '&') s->FUN_00986310();
  if (s->current < s->end) {
   do {
    if (state.character == '<' && (!s->entities || *s->current != '&')) break;
    if (_iswspace(state.character) && whitespace) {
     if (!copied) { used = 0; ((Buffer*)this)->Append(*out, *length); copied = true; }
     ((Buffer*)this)->Write(' '); FUN_00986F40();
    } else {
     if (s->entities && *s->current == '&') {
      if (!copied) { used = 0; ((Buffer*)this)->Append(*out, *length); copied = true; }
      ((Buffer*)this)->Write(state.character);
     } else if (copied) ((Buffer*)this)->Append(*(char* volatile*)&s->current, s->next - s->current);
     else *length += s->next - s->current;
     s->current = s->next;
     if (s->entities && *s->current == '&') s->FUN_00986310();
     else if (s->current < s->end) s->character = FUN_0090E7B0(&s->next);
    }
   } while (*(char* volatile*)&s->current < s->end);
   if (copied) { *out = data; *length = used; }
  }
  if (s->current < s->end && (state.character != '<' || (s->entities && *state.current == '&'))) status = 1;
  else status |= 0x8000;
  state.entities = false;
 }
 return status != 1;
}



