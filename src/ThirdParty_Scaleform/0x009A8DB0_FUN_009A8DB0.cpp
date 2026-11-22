__forceinline unsigned int ReadCharacter(const unsigned short* p) { return *p; }
extern "C" int __cdecl _iswspace(unsigned int);
extern "C" int __cdecl iswalpha(unsigned int);
extern "C" int __cdecl iswalnum(unsigned int);
extern "C" int __cdecl iswxdigit(unsigned int);
extern "C" int __cdecl isdigit(int);
struct Token { int type; const unsigned short* start; unsigned length;
 Token(int t, const unsigned short* p = 0, unsigned n = 0) : start(p), length(n), type(t) {}
};
struct Lexer {
 unsigned short *begin, *end;
 Token current;
 unsigned line, column, unk1C, unk20;
 __forceinline const unsigned short* Advance() {
 begin += current.length;
 line += unk1C; column += unk20;
 current.start = begin; current.length = 1; unk1C = 0; unk20 = 0;
 return begin;
 }
 Token FUN_009A8DB0();
};
// Reads the next token from a wide-character stylesheet.
// FUNCTION: 0x009A8DB0
Token Lexer::FUN_009A8DB0() {
 if (current.type == 10) { return Token(10); }
 const unsigned short *p = Advance();
 if (p == end) { current = Token(10); }
 else if (_iswspace(ReadCharacter(p))) {
   do { if (*p == 10) { ++unk1C; unk20 = 0; } ++unk20; ++p;
      if (p == end || !_iswspace(ReadCharacter(p))) break;
      ++current.length;
   } while (true);
   current.type = 2;
 } else if (iswalpha(ReadCharacter(p)) || *p == '_' || *p == '.') {
   ++unk20; ++p;
   while (p != end && (iswalnum(ReadCharacter(p)) || *p == '-' || *p == '_')) { ++current.length; ++unk20; ++p; }
   current.type = 0;
 } else if (*p == '"') {
   ++unk20; ++p;
   if (p != end) do { if (*p == '"') break; ++current.length; ++(volatile unsigned&)unk20; ++p; } while (p != end);
   ++unk20; ++current.length; current.type = 1;
 } else if (isdigit(ReadCharacter(p))) {
   ++unk20; ++p;
   while (p != end && (isdigit(ReadCharacter(p)) || *p == '.')) { ++current.length; ++unk20; ++p; }
   current.type = 3;
   if (*p == '.') { ++current.length; unk20 += 2; p += 2;
     while (p != end && isdigit(ReadCharacter(p))) { ++current.length; ++unk20; ++p; }
   }
 } else if (*p == '#') {
   ++unk20; ++p;
   while (p != end && iswxdigit(ReadCharacter(p))) { ++current.length; ++unk20; ++p; }
   current.type = 4;
 } else {
   switch (*p) { case ',': ++unk20; current.type=5; break; case ';': ++unk20; current.type=8; break; case ':': ++unk20; current.type=9; break; case '{': ++unk20; current.type=6; break; case '}': ++unk20; current.type=7; break; default: ++unk20; current.type=11; }
 }
 return current;
}

