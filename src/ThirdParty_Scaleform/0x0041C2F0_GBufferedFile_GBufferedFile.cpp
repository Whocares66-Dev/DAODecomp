class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad04[3];
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFile : public GRefCountBase<GFile> {};
class GDelegatedFile : public GFile {
public:
    GFile* unk10;
};
void __stdcall FUN_00419260(void*);
typedef void (__fastcall *ReleaseFn)(GFile*, int);
class GBufferedFile : public GDelegatedFile {
public:
    virtual ~GBufferedFile() throw();
    void FlushBuffer();
    void* unk14;
};
// FUNCTION: 0x0041C2F0
GBufferedFile::~GBufferedFile() throw() {
    if (unk10) FlushBuffer();
    if (unk14) FUN_00419260(unk14);
    if (unk10) {
        ReleaseFn* table = *(ReleaseFn**)((char*)unk10 + 8);
        table[1](unk10, 0);
    }
}
