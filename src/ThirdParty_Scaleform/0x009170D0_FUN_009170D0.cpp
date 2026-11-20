// Closes the zlib stream: seeks the underlying file back, inflateEnd, closes and frees the state.
struct GFileImpl {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int Tell();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int Seek(int pos, int whence);
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int Close();
};
struct GRefHolderVt { int a; void (__fastcall *rel)(void* self, int zero); };
struct GRefHolder { int a; int b; GRefHolderVt* vt; };
struct GZState {
    GFileImpl* file;
    char strm[4];
    unsigned avail;
};
void __stdcall Free(void* ptr);
extern "C" int __cdecl inflateEnd(void* strm);

struct GZLibFile {
    int pad[4];
    GZState* state;
    bool Close();
};

// FUNCTION: 0x009170D0
bool GZLibFile::Close()
{
    GZState* s = state;
    if (!s)
        return false;
    if (s->avail > 0) {
        int pos = s->file->Tell();
        s->file->Seek(pos - s->avail, 0);
    }
    int r = inflateEnd(state->strm);
    state->file->Close();
    s = state;
    if (s) {
        if (s->file)
            ((GRefHolder*)s->file)->vt->rel(s->file, 0);
        Free(s);
    }
    state = 0;
    return r == 0;
}
