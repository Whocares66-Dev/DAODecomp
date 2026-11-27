struct Parser {
  char pad[0x118];
  int(__cdecl *processor)(Parser *, const char *, const char *, const char **);
};
int __fastcall initializeEncoding(Parser *);
int __cdecl prologProcessor(Parser *, const char *, const char *,
                            const char **);

// FUNCTION: 0x00853E80
int __cdecl prologInitProcessor(Parser *parser, const char *s, const char *end,
                                const char **nextPtr) {
  int result = initializeEncoding(parser);
  if (result == 0) {
    parser->processor = prologProcessor;
    result = prologProcessor(parser, s, end, nextPtr);
  }
  return result;
}
