#include <string.h>
class GFile {
public:
 virtual ~GFile();
 virtual void GetFilePath(); virtual void IsValid(); virtual void vf0C();
 virtual void Tell(); virtual void LTell(); virtual void GetLength(); virtual void LGetLength();
 virtual void GetErrorCode(); virtual int Write(const void*, int);
};
enum BufferModeType { Mode0, Mode1, Mode2 };
class GBufferedFile {
public:
 virtual bool Flush();
 int pad04[2];
 GFile* unk10;
 char* unk14;
 int unk18, unk1C, unk20, unk24;
 unsigned __int64 unk28;
 bool SetBufferMode(BufferModeType);
 void FlushBuffer();
 int Write(const unsigned char*, int);
};
// FUNCTION: 0x0041C390
int GBufferedFile::Write(const unsigned char* data, int count) {
 if (unk18 != 2 && !SetBufferMode(Mode2)) {
  int result = unk10->Write(data, count);
  if (result > 0) unk28 += result;
  return result;
 }
 if (0x1ff8 - unk1C < count) {
  FlushBuffer();
  if (count > 0x1000) {
   int result = unk10->Write(data, count);
   if (result > 0) unk28 += result;
   return result;
  }
 }
 memcpy(unk14 + unk1C, data, count);
 unk1C += count;
 return count;
}
