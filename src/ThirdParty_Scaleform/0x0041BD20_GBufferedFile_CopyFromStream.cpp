class GFile {
public:
 virtual ~GFile();
 virtual void GetFilePath(); virtual void IsValid(); virtual void vf0C();
 virtual void Tell(); virtual void LTell(); virtual void GetLength(); virtual void LGetLength();
 virtual void GetErrorCode(); virtual int Write(const void*, int); virtual int Read(void*, int);
};
class GBufferedFile : public GFile {
public:
 virtual int CopyFromStream(GFile*, int);
};
// FUNCTION: 0x0041BD20
int GBufferedFile::CopyFromStream(GFile* stream, int count) {
 char buffer[0x4000];
 int total = 0;
 while (count) {
   int size = 1;
   if (count <= 0x4000) size = count;
   int read = stream->Read(buffer, size);
   int written = 0;
   if (read > 0) written = Write(buffer, read);
   total += written;
   count -= written;
   if (written < size) break;
 }
 return total;
}

