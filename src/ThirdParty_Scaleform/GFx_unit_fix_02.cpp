// FLAGS: /O2 /Ob1 /Oy /GS- /EHsc /Gy /GF /MT /GR
template <class T> class __declspec(novtable) GFxLogBase;
#include "GFile.h"
#include "GFxLog.h"
#include "GASFnCall.h" // verified class header (tools/adopt.py)

typedef void(__thiscall *Fn0)(GFile *);
typedef void(__fastcall *Fn1)(GFile *, int);
struct Vt8
{
    Fn0 f0;
    Fn1 f1;
};

__forceinline void Read32(GFile *source, unsigned &v)
{
    v = 0;
    source->Read((UByte *)&v, 4);
}
struct Info
{
    char pad[0x14];
    int flags;
};
struct GFxZlibState
{
    virtual void vf0();
    virtual GFile *Create(GFile *);
};
struct GFxStream;
struct Record
{
    int ptr;
    int pad4, pad8;
    unsigned short version;
    void FUN_00913E50(GFxStream *, int);
};
__forceinline Record *GetRecord(Record *r)
{
    return r->ptr ? r : 0;
}
struct GFxStream
{
    virtual ~GFxStream() throw();
    int unk4;
    Info *info;
    int unkC;
    GFile *src;
    char flag14, flag15;
    char pad16[0x12];
    int pos, size, offset;
    unsigned char *buffer;
    int capacity;
    char storage[0x200];
    void Initialize(GFile *, GFxLog *, Info *);
    bool FUN_00915C40(int);
    void FUN_009165C0(float *);
    int FUN_00916220();
    void FUN_00915E80();
};
struct GFxSWFProcessInfo
{
    GFxStream Stream;
    int start, end, length, version;
    float bounds[4];
    float rate;
    unsigned frames, flags;
    Record record;
    bool Initialize(GFile *, GFxLog *, GFxZlibState *, Info *, bool);
};
// Reads an SWF header and initializes the stream.
// FUNCTION: 0x00913F80
bool GFxSWFProcessInfo::Initialize(GFile *file, GFxLog *log, GFxZlibState *zlib, Info *info, bool verbose)
{
    GFile *source = file;
    start = source->Tell();
    volatile unsigned hdr;
    volatile unsigned rawlen;
    Read32(source, (unsigned &)hdr);
    Read32(source, (unsigned &)rawlen);
    unsigned len = rawlen;
    end = start + len;
    flags = 0;
    unsigned header = hdr;
    unsigned ver = header >> 24;
    bool compressed = (unsigned char)header == 'C';
    unsigned magic = header & 0xffffff;
    length = len;
    version = ver;
    if (magic != 0x535746 && magic != 0x535743 && magic != 0x584647 && magic != 0x584643)
    {
        if (log)
            log->LogError("Error: GFxLoader read failed - file does not start with a "
                          "SWF header\n");
        return false;
    }
    if ((header & 0xff0000) == 0x580000)
        flags = 0x10;
    if (compressed)
        flags |= 1;
    if (!log || !info || !(info->flags & 1))
        verbose = false;
    if (verbose)
        log->LogMessageByType(GFxLog::Log_Parse, "SWF File version = %d, File length = %d\n", ver, len);
    ((Vt8 *)source->pRefCountImpl)->f0(source);
    GFile *stream = source;
    if (compressed)
    {
        if (!zlib)
        {
            if (log)
                log->LogError("Error: GFxLoader - unable to read compressed SWF data; "
                              "GFxZlibState is not set.\n");
            ((Vt8 *)source->pRefCountImpl)->f1(source, 0);
            return false;
        }
        if (verbose)
            log->LogMessageByType(GFxLog::Log_Parse, "SWF file is compressed.\n");
        stream = zlib->Create(source);
        ((Vt8 *)source->pRefCountImpl)->f1(source, 0);
        end = length - 8;
    }
    Stream.Initialize(stream, log, info);
    Stream.FUN_009165C0(bounds);
    Stream.flag15 = 0;
    if (Stream.size - Stream.pos < 2)
        Stream.FUN_00915C40(2);
    int p = (volatile int &)Stream.pos;
    unsigned char *&bytes = Stream.buffer;
    unsigned short r = (bytes[p + 1] << 8) | bytes[p];
    Stream.pos = p + 2;
    Stream.flag15 = 0;
    rate = (float)(r * 0.00390625);
    if (Stream.size - Stream.pos < 2)
        Stream.FUN_00915C40(2);
    p = Stream.pos;
    unsigned short n = (Stream.buffer[p + 1] << 8) | Stream.buffer[p];
    Stream.pos = p + 2;
    frames = n;
    if ((flags & 0x10) && (unsigned)(Stream.offset - Stream.size + Stream.pos) < (unsigned)end)
    {
        if (Stream.FUN_00916220() == 1000)
        {
            record.FUN_00913E50(&Stream, 1000);
            if (((unsigned)GetRecord(&record)->version & 0xffffff00u) != 0x200)
            {
                if (log)
                    log->LogError("Error: GFxLoader read failed - incompatible GFX file, "
                                  "version 2.x expected\n");
                if (stream)
                    ((Vt8 *)stream->pRefCountImpl)->f1(stream, 0);
                return false;
            }
            Stream.FUN_00915E80();
        }
        else
        {
            if (log)
                log->LogError("Error: GFxLoader read failed - no ExporterInfo tag in "
                              "GFX file header\n");
            if (stream)
                ((Vt8 *)stream->pRefCountImpl)->f1(stream, 0);
            return false;
        }
    }
    if (stream)
        ((Vt8 *)stream->pRefCountImpl)->f1(stream, 0);
    return true;
}
