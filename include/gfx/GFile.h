#ifndef INC_GFILE_H
#define INC_GFILE_H

#include "GRefCount.h"
#include "GFunctions.h"
#include "GTypes.h"

#include <stdio.h>

class GFileConstants;
class GFile;
class GDelegatedFile;
class GBufferedFile;
class GSysFile;

class GFileConstants
{
  public:
    enum OpenFlags
    {
        Open_Read = 1,
        Open_Write = 2,
        Open_ReadWrite = 3,

        Open_Truncate = 4,

        Open_Create = 8,

        Open_CreateOnly = 24,

        Open_NoFollow = 32,

        Open_NoFollowOut = 64
    };

    enum Modes
    {
        Mode_Read = 0444,
        Mode_Write = 0222,
        Mode_Execute = 0111,

        Mode_ReadWrite = 0666
    };

    enum SeekOps
    {
        Seek_Set = 0,
        Seek_Cur = 1,
        Seek_End = 2
    };

    enum Errors
    {
        Error_FileNotFound = 0x1001,
        Error_Access = 0x1002,
        Error_IOError = 0x1003,
        Error_DiskFull = 0x1004
    };
};

class GFile : public GRefCountBase<GFile>, public GFileConstants
{
  public:
    GFile();

    virtual const char *GetFilePath() = 0;

    virtual bool IsValid() = 0;

    virtual bool IsWritable() = 0;

    virtual SInt Tell() = 0;
    virtual SInt64 LTell() = 0;

    virtual SInt GetLength() = 0;
    virtual SInt64 LGetLength() = 0;

    virtual SInt GetErrorCode() = 0;

    virtual SInt Write(const UByte *pbufer, SInt numBytes) = 0;

    virtual SInt Read(UByte *pbufer, SInt numBytes) = 0;

    virtual SInt SkipBytes(SInt numBytes) = 0;

    virtual SInt BytesAvailable() = 0;

    virtual bool Flush() = 0;

    GINLINE bool IsEOF()
    {
        return !BytesAvailable();
    }

    virtual SInt Seek(SInt offset, SInt origin = Seek_Set) = 0;
    virtual SInt64 LSeek(SInt64 offset, SInt origin = Seek_Set) = 0;

    SInt SeekToBegin()
    {
        return Seek(0);
    }
    SInt SeekToEnd()
    {
        return Seek(0, Seek_End);
    }
    SInt Skip(SInt numBytesArg)
    {
        return Seek(numBytesArg, Seek_Cur);
    }

    virtual bool ChangeSize(SInt newSize) = 0;

    virtual SInt CopyFromStream(GFile *pstream, SInt byteSize) = 0;

    virtual bool Close() = 0;

  private:
    UInt64 PRead64()
    {
        UInt64 vVar = 0;
        Read((UByte *)&vVar, 8);
        return vVar;
    }
    UInt32 PRead32()
    {
        UInt32 vVar = 0;
        Read((UByte *)&vVar, 4);
        return vVar;
    }
    UInt16 PRead16()
    {
        UInt16 vVar = 0;
        Read((UByte *)&vVar, 2);
        return vVar;
    }
    UInt8 PRead8()
    {
        UInt8 vVar = 0;
        Read((UByte *)&vVar, 1);
        return vVar;
    }
    void PWrite64(UInt64 vArg)
    {
        Write((UByte *)&vArg, 8);
    }
    void PWrite32(UInt32 vArg)
    {
        Write((UByte *)&vArg, 4);
    }
    void PWrite16(UInt16 vArg)
    {
        Write((UByte *)&vArg, 2);
    }
    void PWrite8(UInt8 vArg)
    {
        Write((UByte *)&vArg, 1);
    }

  public:
    GINLINE void WriteUByte(UByte v)
    {
        PWrite8((UInt8)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteSByte(SByte v)
    {
        PWrite8((UInt8)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteUInt8(UInt8 v)
    {
        PWrite8((UInt8)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteSInt8(SInt8 v)
    {
        PWrite8((UInt8)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteUInt16(UInt16 v)
    {
        PWrite16((UInt16)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteSInt16(SInt16 v)
    {
        PWrite16((UInt16)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteUInt32(UInt32 v)
    {
        PWrite32((UInt32)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteSInt32(SInt32 v)
    {
        PWrite32((UInt32)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteUInt64(UInt64 v)
    {
        PWrite64((UInt64)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteSInt64(SInt64 v)
    {
        PWrite64((UInt64)GByteUtil::SystemToLE(v));
    }
    GINLINE void WriteFloat(Float v)
    {
        v = GByteUtil::SystemToLE(v);
        Write((UByte *)&v, 4);
    }
    GINLINE void WriteDouble(Double v)
    {
        v = GByteUtil::SystemToLE(v);
        Write((UByte *)&v, 8);
    }

    GINLINE void WriteUByteBE(UByte v)
    {
        PWrite8((UInt8)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteSByteBE(SByte v)
    {
        PWrite8((UInt8)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteUInt8BE(UInt16 v)
    {
        PWrite8((UInt8)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteSInt8BE(SInt16 v)
    {
        PWrite8((UInt8)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteUInt16BE(UInt16 v)
    {
        PWrite16((UInt16)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteSInt16BE(UInt16 v)
    {
        PWrite16((UInt16)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteUInt32BE(UInt32 v)
    {
        PWrite32((UInt32)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteSInt32BE(UInt32 v)
    {
        PWrite32((UInt32)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteUInt64BE(UInt64 v)
    {
        PWrite64((UInt64)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteSInt64BE(UInt64 v)
    {
        PWrite64((UInt64)GByteUtil::SystemToBE(v));
    }
    GINLINE void WriteFloatBE(Float v)
    {
        v = GByteUtil::SystemToBE(v);
        Write((UByte *)&v, 4);
    }
    GINLINE void WriteDoubleBE(Double v)
    {
        v = GByteUtil::SystemToBE(v);
        Write((UByte *)&v, 8);
    }

    GINLINE UByte ReadUByte()
    {
        return (UByte)GByteUtil::LEToSystem(PRead8());
    }
    GINLINE SByte ReadSByte()
    {
        return (SByte)GByteUtil::LEToSystem(PRead8());
    }
    GINLINE UInt8 ReadUInt8()
    {
        return (UInt8)GByteUtil::LEToSystem(PRead8());
    }
    GINLINE SInt8 ReadSInt8()
    {
        return (SInt8)GByteUtil::LEToSystem(PRead8());
    }
    GINLINE UInt16 ReadUInt16()
    {
        return (UInt16)GByteUtil::LEToSystem(PRead16());
    }
    GINLINE SInt16 ReadSInt16()
    {
        return (SInt16)GByteUtil::LEToSystem(PRead16());
    }
    GINLINE UInt32 ReadUInt32()
    {
        return (UInt32)GByteUtil::LEToSystem(PRead32());
    }
    GINLINE SInt32 ReadSInt32()
    {
        return (SInt32)GByteUtil::LEToSystem(PRead32());
    }
    GINLINE UInt64 ReadUInt64()
    {
        return (UInt64)GByteUtil::LEToSystem(PRead64());
    }
    GINLINE SInt64 ReadSInt64()
    {
        return (SInt64)GByteUtil::LEToSystem(PRead64());
    }
    GINLINE Float ReadFloat()
    {
        Float v = 0.0f;
        Read((UByte *)&v, 4);
        return GByteUtil::LEToSystem(v);
    }
    GINLINE Double ReadDouble()
    {
        Double v = 0.0;
        Read((UByte *)&v, 8);
        return GByteUtil::LEToSystem(v);
    }

    GINLINE UByte ReadUByteBE()
    {
        return (UByte)GByteUtil::BEToSystem(PRead8());
    }
    GINLINE SByte ReadSByteBE()
    {
        return (SByte)GByteUtil::BEToSystem(PRead8());
    }
    GINLINE UInt8 ReadUInt8BE()
    {
        return (UInt8)GByteUtil::BEToSystem(PRead8());
    }
    GINLINE SInt8 ReadSInt8BE()
    {
        return (SInt8)GByteUtil::BEToSystem(PRead8());
    }
    GINLINE UInt16 ReadUInt16BE()
    {
        return (UInt16)GByteUtil::BEToSystem(PRead16());
    }
    GINLINE SInt16 ReadSInt16BE()
    {
        return (SInt16)GByteUtil::BEToSystem(PRead16());
    }
    GINLINE UInt32 ReadUInt32BE()
    {
        return (UInt32)GByteUtil::BEToSystem(PRead32());
    }
    GINLINE SInt32 ReadSInt32BE()
    {
        return (SInt32)GByteUtil::BEToSystem(PRead32());
    }
    GINLINE UInt64 ReadUInt64BE()
    {
        return (UInt64)GByteUtil::BEToSystem(PRead64());
    }
    GINLINE SInt64 ReadSInt64BE()
    {
        return (SInt64)GByteUtil::BEToSystem(PRead64());
    }
    GINLINE Float ReadFloatBE()
    {
        Float v = 0.0f;
        Read((UByte *)&v, 4);
        return GByteUtil::BEToSystem(v);
    }
    GINLINE Double ReadDoubleBE()
    {
        Double v = 0.0;
        Read((UByte *)&v, 8);
        return GByteUtil::BEToSystem(v);
    }
};

#ifndef GFILE_OUT_OF_LINE
__forceinline GFile::GFile()
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
}
#endif

class GDelegatedFile : public GFile
{
  protected:
    GPtr<GFile> pFile;

    __forceinline GDelegatedFile() throw() : pFile(0)
    {
    }
    GDelegatedFile(const GDelegatedFile &sourceArg) : GFile()
    {
        GUNUSED(sourceArg);
    }

  public:
    GDelegatedFile(GFile *fileArg) : pFile(fileArg)
    {
    }

    virtual const char *GetFilePath()
    {
        return pFile->GetFilePath();
    }

    virtual bool IsValid()
    {
        return pFile && pFile->IsValid();
    }
    virtual bool IsWritable()
    {
        return pFile->IsWritable();
    }

    virtual SInt Tell()
    {
        return pFile->Tell();
    }
    virtual SInt64 LTell()
    {
        return pFile->LTell();
    }

    virtual SInt GetLength()
    {
        return pFile->GetLength();
    }
    virtual SInt64 LGetLength()
    {
        return pFile->LGetLength();
    }

    virtual SInt GetErrorCode()
    {
        return pFile->GetErrorCode();
    }

    virtual SInt Write(const UByte *bufferArg, SInt numBytesArg)
    {
        return pFile->Write(bufferArg, numBytesArg);
    }
    virtual SInt Read(UByte *bufferArg, SInt numBytesArg)
    {
        return pFile->Read(bufferArg, numBytesArg);
    }

    virtual SInt SkipBytes(SInt numBytesArg)
    {
        return pFile->SkipBytes(numBytesArg);
    }

    virtual SInt BytesAvailable()
    {
        return pFile->BytesAvailable();
    }

    virtual bool Flush()
    {
        return pFile->Flush();
    }

    virtual SInt Seek(SInt offsetArg, SInt originArg = Seek_Set)
    {
        return pFile->Seek(offsetArg, originArg);
    }
    virtual SInt64 LSeek(SInt64 offsetArg, SInt originArg = Seek_Set)
    {
        return pFile->LSeek(offsetArg, originArg);
    }

    virtual bool ChangeSize(SInt newSizeArg)
    {
        return pFile->ChangeSize(newSizeArg);
    }
    virtual SInt CopyFromStream(GFile *streamArg, SInt byteSizeArg)
    {
        return pFile->CopyFromStream(streamArg, byteSizeArg);
    }

    virtual bool Close()
    {
        return pFile->Close();
    }
};

class GBufferedFile : public GDelegatedFile
{
  protected:
    enum BufferModeType
    {
        NoBuffer,
        ReadBuffer,
        WriteBuffer
    };

    UByte *pBuffer;
    BufferModeType BufferMode;

    UInt Pos;

    UInt DataSize;

    SInt64 FilePos;

    GEXPORT bool SetBufferMode(BufferModeType mode);

    GEXPORT void FlushBuffer();

    GEXPORT void LoadBuffer();

    GEXPORT GBufferedFile();
    GINLINE GBufferedFile(const GBufferedFile &source) : GDelegatedFile()
    {
        GUNUSED(source);
    }

  public:
    GEXPORT GBufferedFile(GFile *pfile);
    GEXPORT ~GBufferedFile() throw();

    GEXPORT virtual SInt Tell();
    GEXPORT virtual SInt64 LTell();

    GEXPORT virtual SInt GetLength();
    GEXPORT virtual SInt64 LGetLength();

    GEXPORT virtual SInt Write(const UByte *pbufer, SInt numBytes);
    GEXPORT virtual SInt Read(UByte *pbufer, SInt numBytes);

    GEXPORT virtual SInt SkipBytes(SInt numBytes);

    GEXPORT virtual SInt BytesAvailable();

    GEXPORT virtual bool Flush();

    GEXPORT virtual SInt Seek(SInt offset, SInt origin = Seek_Set);
    GEXPORT virtual SInt64 LSeek(SInt64 offset, SInt origin = Seek_Set);

    GEXPORT virtual bool ChangeSize(SInt newSize);
    GEXPORT virtual SInt CopyFromStream(GFile *pstream, SInt byteSize);

    GEXPORT virtual bool Close();
};

struct GFileStat
{

    SInt64 ModifyTime;
    SInt64 AccessTime;
    SInt64 FileSize;

    bool operator==(const GFileStat &statArg) const
    {
        return ((ModifyTime == statArg.ModifyTime) && (AccessTime == statArg.AccessTime) &&
                (FileSize == statArg.FileSize));
    }
};

#ifdef GFC_USE_SYSFILE

class GSysFile : public GDelegatedFile
{
  protected:
    GSysFile(const GSysFile &sourceArg) : GDelegatedFile()
    {
        GUNUSED(sourceArg);
    }

  public:
    GEXPORT GSysFile();

    GEXPORT GSysFile(const char *ppath, SInt flags = Open_Read, SInt mode = Mode_ReadWrite);

    GEXPORT bool Open(const char *ppath, SInt flags = Open_Read, SInt mode = Mode_ReadWrite);

    GINLINE bool Create(const char *ppath, SInt mode = Mode_ReadWrite)
    {
        return Open(ppath, Open_ReadWrite | Open_Create, mode);
    }

    GEXPORT static bool GetFileStat(GFileStat *pfileStats, const char *ppath);

    GEXPORT virtual SInt GetErrorCode();

    GEXPORT virtual bool IsValid();

    GEXPORT virtual bool Close();
};

#endif

#ifdef GFC_OS_WII
GFile *GFileWiiDvdOpen(const char *ppath, SInt flags = GFile::Open_Read);
#elif defined(GFC_OS_PS2)
GFile *GFilePS2Open(const char *ppath, SInt flags = GFile::Open_Read);
#elif defined(GFC_OS_PSP)
GFile *GFilePSPOpen(const char *ppath, SInt flags = GFile::Open_Read);
#endif

class GMemoryFile : public GFile
{
  public:
    const char *GetFilePath()
    {
        return FilePath;
    }

    bool IsValid()
    {
        return Valid;
    }
    bool IsWritable()
    {
        return false;
    }

    bool Flush()
    {
        return true;
    }
    SInt GetErrorCode()
    {
        return 0;
    }

    SInt Tell()
    {
        return FileIndex;
    }
    SInt64 LTell()
    {
        return (SInt64)FileIndex;
    }

    SInt GetLength()
    {
        return FileSize;
    }
    SInt64 LGetLength()
    {
        return (SInt64)FileSize;
    }

    bool Close()
    {
        Valid = false;
        return false;
    }

    SInt CopyFromStream(GFile *streamArg, SInt byteSizeArg)
    {
        GUNUSED2(streamArg, byteSizeArg);
        return 0;
    }

    SInt Write(const UByte *bufferArg, SInt numBytesArg)
    {
        GUNUSED2(bufferArg, numBytesArg);
        return 0;
    }

    SInt Read(UByte *buferArg, SInt numBytesArg)
    {
        if (FileIndex + numBytesArg > FileSize)
        {
            numBytesArg = FileSize - FileIndex;
        }

        if (numBytesArg > 0)
        {
            ::memcpy(buferArg, &FileData[FileIndex], numBytesArg);

            FileIndex += numBytesArg;
        }

        return numBytesArg;
    }

    SInt SkipBytes(SInt numBytesArg)
    {
        if (FileIndex + numBytesArg > FileSize)
        {
            numBytesArg = FileSize - FileIndex;
        }

        FileIndex += numBytesArg;

        return numBytesArg;
    }

    SInt BytesAvailable()
    {
        return (FileSize - FileIndex);
    }

    SInt Seek(SInt offsetArg, SInt originArg = Seek_Set)
    {
        switch (originArg)
        {
        case Seek_Set:
            FileIndex = offsetArg;
            break;
        case Seek_Cur:
            FileIndex += offsetArg;
            break;
        case Seek_End:
            FileIndex = FileSize - offsetArg;
            break;
        }

        return FileIndex;
    }

    SInt64 LSeek(SInt64 offsetArg, SInt originArg = Seek_Set)
    {
        return (SInt64)Seek((SInt)offsetArg, originArg);
    }

    bool ChangeSize(SInt newSizeArg)
    {
        FileSize = newSizeArg;
        return true;
    }

  public:
    GMemoryFile(const char *pFileNameArg, const UByte *pBufferArg, SInt buffSizeArg)
    {
        FilePath = pFileNameArg;
        FileData = pBufferArg;
        FileSize = buffSizeArg;
        FileIndex = 0;
        Valid = (pFileNameArg && pBufferArg && buffSizeArg > 0) ? true : false;
    }

  private:
    const char *FilePath;
    const UByte *FileData;
    SInt FileSize;
    SInt FileIndex;
    bool Valid;
};

#endif
