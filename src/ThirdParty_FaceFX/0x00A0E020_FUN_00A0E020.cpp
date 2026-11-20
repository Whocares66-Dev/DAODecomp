struct FxStream {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void Read(void*, int); virtual void Write(void*, int);
};
struct FxArchive { FxStream* stream; int mode; int endian; char active; };
__forceinline bool Saving(FxArchive* a) { if(a->mode==4 || a->mode==2 || a->mode==3) return true; return false; }
// Serializes a four-byte value, reversing its byte order when needed.
// FUNCTION: 0x00A0E020
FxArchive& FUN_00A0E020(FxArchive& input, unsigned* value) {
 FxArchive* archive = &input;
 FxArchive* result = archive;
 if (archive->active != 0) {
  if (Saving(archive)) {
   if (archive->endian == 1) {
    unsigned temp = *value;
    unsigned i = 0, j = 3;
    do {
     ((unsigned char*)&temp)[i] ^= ((unsigned char*)&temp)[j];
     ((unsigned char*)&temp)[j] ^= ((unsigned char*)&temp)[i];
     ((unsigned char*)&temp)[i] ^= ((unsigned char*)&temp)[j];
     ++i; --j;
    } while (i < j);
    result->stream->Write(&temp, 4);
   } else result->stream->Write(value, 4);
   return *result;
  } else {
   result->stream->Read(value, 4);
   if (result->endian == 1) {
    unsigned i = 0, j = 3;
    do {
     ((unsigned char*)value)[i] ^= ((unsigned char*)value)[j];
     ((unsigned char*)value)[j] ^= ((unsigned char*)value)[i];
     ((unsigned char*)value)[i] ^= ((unsigned char*)value)[j];
     ++i; --j;
    } while (i < j);
   }
  }
 }
 return *result;
}

