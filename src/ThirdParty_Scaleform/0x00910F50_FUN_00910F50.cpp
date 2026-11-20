struct Stream { char pad[0x15]; char flag; char pad16[0x12]; int pos, end; char pad30[4]; unsigned char* data; void FUN_00915C40(int); };
struct Context { char pad[0x1c]; char log[12]; struct Attr* attr; char pad2c[4]; Stream stream; char pad68[0x310-0x68]; Stream* active; };
struct Attr { char pad[0x64]; unsigned int flags; };
void FUN_009105E0(char*, const char*, ...);
// Reads file attributes and logs the enabled flags.
// FUNCTION: 0x00910F50
void __stdcall FUN_00910F50(Context* ctx, int unused) {
 Stream* s = ctx->active;
 if (!s) s = &ctx->stream;
 s->flag = 0;
 if (s->end - s->pos < 2) s->FUN_00915C40(2);
 unsigned short flags=(s->data[s->pos+1]<<8)|s->data[s->pos]; s->pos+=2;
 ctx->attr->flags = flags;
 if (flags) {
  char* log = ctx->log;
  FUN_009105E0(log, "  fileAttr:");
  char sep = ' ';
  if (flags & 1) { FUN_009105E0(log, "%cUseNetwork", ' '); sep = ','; }
  if (flags & 0x10) FUN_009105E0(log, "%cHasMetadata", sep);
  FUN_009105E0(log, "\n");
 }
}

