#include <stdlib.h>
namespace NXU {
class SchemaStream { public: void writeMem(const void*, unsigned); void __cdecl myprintf(const char*, ...); };
struct Buffer { char *first, *last, *end; unsigned size() const { return unsigned(last-first); } char* data() const { return first; } ~Buffer() { if (first) free(first); first=0; last=0; end=0; } };
class SchemaBlock { public: SchemaStream* stream; const char* name; Buffer a; int unk14; Buffer b; int unk24; int unk28; bool unk2c; ~SchemaBlock(); };
}
// FUNCTION: 0x008B8350
NXU::SchemaBlock::~SchemaBlock() {
 if (stream) {
  if (unk2c) {
   if (b.size() > 0) stream->writeMem(b.data(), b.size());
   for (int i=0; i<unk28; ++i) stream->myprintf("  ");
   stream->myprintf("</%s>\r\n",name);
  } else {
   stream->writeMem(a.data(),a.size());
   if (b.size() > 0) {
    stream->myprintf(">\r\n");
    stream->writeMem(b.data(),b.size());
    for (int i=0;i<unk28;++i) stream->myprintf("  ");
    stream->myprintf("</%s>\r\n",name);
   } else stream->myprintf("/>\r\n");
  }
 }
}

