#ifndef INC_GFILEFILE_H
#define INC_GFILEFILE_H

#include "GFile.h"

// GFILEFile: the stdio-backed GFile (RTTI .?AVGFILEFile@@, base GFile).
// size 0x28: the allocation before the constructor (push 0x28; call 0x419220;
// call 0x41C940 at 0x41CA90). vftable 0xAE0C14, 19 slots, one per GFile virtual
// (slot 0 the destructor, 0x41CA50).
class GFILEFile : public GFile
{
  protected:
    char *Name;       // 0x10: copy of the path (allocated, strlen+1 bytes, copied in
                      // 0x41C940)
    bool Opened;      // 0x14: set from the fopen result; slot 2 IsValid returns it
                      // (0x41C5D0)
    FILE *FileHandle; // 0x18: the fopen result; read by
                      // Tell/Read/Write/Seek/Close (0x41C600...)
    int OpenFlags;    // 0x1C: the flags argument; bit 2 tested by IsWritable
                      // (0x41C5E0)
    int ErrorCode;    // 0x20: slot 8 GetErrorCode returns it (0x009601A0); set by
                      // the I/O methods
    int LastOp;       // 0x24: 0 none, 1 read, 2 write; a change of direction forces an
                      // fseek-style call (0x41C6B0/0x41C710)

  public:
    GFILEFile(const char *path, int flags, int mode);
    virtual ~GFILEFile()
    {
        if (Opened)
            Close();
        if (Name)
            GFREE(Name);
    }

    virtual const char *GetFilePath();                           // 1: returns Name (0x41F050)
    virtual bool IsValid();                                      // 2: 0x41C5D0
    virtual bool IsWritable();                                   // 3: 0x41C5E0
    virtual SInt Tell();                                         // 4: 0x41C600
    virtual SInt64 LTell();                                      // 5: 0x41C630
    virtual SInt GetLength();                                    // 6: 0x41C660
    virtual SInt64 LGetLength();                                 // 7: 0x00522FE0 (folded with
                                                                 // GUI::ScaleformResourceFile::LGetLength)
    virtual SInt GetErrorCode();                                 // 8: returns ErrorCode (0x009601A0)
    virtual SInt Write(const UByte *pbuffer, SInt numBytes);     // 9: 0x41C6B0
    virtual SInt Read(UByte *pbuffer, SInt numBytes);            // 10: 0x41C710
    virtual SInt SkipBytes(SInt numBytes);                       // 11: 0x41C770
    virtual SInt BytesAvailable();                               // 12: 0x41C7C0
    virtual bool Flush();                                        // 13: 0x41C810
    virtual SInt Seek(SInt offset, SInt origin = Seek_Set);      // 14: 0x41C830
    virtual SInt64 LSeek(SInt64 offset, SInt origin = Seek_Set); // 15: 0x00916BC0
    virtual bool ChangeSize(SInt newSize);                       // 16: 0x41C8A0 (sets ErrorCode 0x1003, returns false)
    virtual SInt CopyFromStream(GFile *pstream,
                                SInt byteSize); // 17: 0x41BD20 (folded with
                                                // GBufferedFile::CopyFromStream)
    virtual bool Close();                       // 18: 0x41C8B0
};

#endif
