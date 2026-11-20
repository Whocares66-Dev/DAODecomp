class GFile {
public:
 virtual ~GFile();
 virtual void GetFilePath(); virtual void IsValid(); virtual void vf0C();
 virtual void Tell(); virtual void LTell(); virtual void GetLength(); virtual void LGetLength();
 virtual void GetErrorCode(); virtual void Write(); virtual void Read(); virtual void SkipBytes();
 virtual void BytesAvailable(); virtual void Flush(); virtual int Seek(int, int);
};
class GBufferedFile {
public:
 virtual ~GBufferedFile();
 int pad04[2]; GFile* unk10; void* unk14; int unk18; unsigned unk1C, unk20, unk24; unsigned __int64 unk28;
 void FlushBuffer();
 int Seek(int, int);
};
// FUNCTION: 0x0041C120
int GBufferedFile::Seek(int offset, int origin) {
 if (origin == 1) {
  unsigned pos = unk1C;
  if (pos + offset < unk20) { unk1C = pos + offset; return unk1C + (unsigned)unk28 - unk20; }
 } else if (origin == 0) {
  if ((unsigned __int64)(unsigned)offset >= unk28 - unk20 && (unsigned __int64)(unsigned)offset < unk28) {
   unk1C = unk20 - (unsigned)unk28 + offset;
   return unk1C - unk20 + (unsigned)unk28;
  }
 }
 FlushBuffer();
 return (int)(unk28 = unk10->Seek(offset, origin));
}



