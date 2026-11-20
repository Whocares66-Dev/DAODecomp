typedef unsigned char Byte;

struct z_stream_s {
    Byte* next_in;
    unsigned avail_in;
    unsigned long total_in;
    Byte* next_out;
    unsigned avail_out;
    unsigned long total_out;
    char* msg;
    struct internal_state* state;
    void* (__cdecl *zalloc)(void*, unsigned, unsigned);
    void (__cdecl *zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int __cdecl inflate(z_stream_s*, int);

struct GFile {
    virtual ~GFile();
    virtual const char* GetFilePath() const;
    virtual bool IsValid() const;
    virtual bool IsWritable() const;
    virtual int Tell() const;
    virtual __int64 LTell() const;
    virtual int GetLength() const;
    virtual __int64 LGetLength() const;
    virtual int GetErrorCode() const;
    virtual int Write(const Byte*, int);
    virtual int Read(Byte*, int);
};

struct StreamState {
    GFile* file;
    z_stream_s stream;
    int compressedStart;
    int position;
    bool ended;
    int error;
    int unk4C, unk50, unk54;
    Byte history[0x400];
    Byte buffer[0x1000];

    __forceinline int ReadChunks(int);
    int FUN_00916CD0(Byte*, int);
};

__forceinline int StreamState::ReadChunks(int size) {
    for (;;) {
        if (!stream.avail_in) {
            int n = file->Read(buffer, sizeof(buffer));
            if (!n)
                break;
            stream.next_in = buffer;
            stream.avail_in = n;
        }
        int result = inflate(&stream, 2);
        if (result == 1) {
            int count = size - stream.avail_out;
            position += count;
            ended = true;
            return count;
        }
        if (result != 0) {
            error = 1;
            break;
        }
        if (!stream.avail_out)
            break;
    }
    int count = size - stream.avail_out;
    position += count;
    return count;
}

// Inflates into the destination, refilling the compressed input from the wrapped file.
// FUNCTION: 0x00916CD0
int StreamState::FUN_00916CD0(Byte* out, int size) {
    if (error)
        return 0;

    stream.next_out = out;
    stream.avail_out = size;
    return ReadChunks(size);
}

