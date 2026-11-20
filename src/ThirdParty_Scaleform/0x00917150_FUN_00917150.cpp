class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int unk4; int unk8; int unkC; };
class GFile {
public:
 virtual void v0(); virtual void v4(); virtual void v8(); virtual void vC();
 virtual int Tell();
 virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
 virtual int Seek(int, int);
};
class GZLibFile : public GRefCountBaseImpl {
public:
 struct Stream { GFile* file; unsigned unk4; unsigned remaining; };
 Stream* stream;
 virtual ~GZLibFile() throw();
};
typedef void (__fastcall *ReleaseFn)(GFile*, int);
namespace GMemory { void __stdcall Free(void*); }
extern "C" int __cdecl inflateEnd(void*);
// Releases the decompression stream and its wrapped file.
// FUNCTION: 0x00917150
GZLibFile::~GZLibFile() throw() {
 Stream* s = stream;
 if (s) {
  if (s->remaining > 0) { int pos = s->file->Tell(); s->file->Seek(pos - s->remaining, 0); }
  inflateEnd(&stream->unk4);
  s = stream;
  if (s) { if (s->file) { ReleaseFn* table = *(ReleaseFn**)((char*)s->file + 8); table[1](s->file, 0); } GMemory::Free(s); }
 }
}

