#include <string.h>
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    void SetRefCountMode(int) throw();
    virtual ~GRefCountBaseImpl() throw();
    int pad04[3];
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFile : public GRefCountBase<GFile> {
public:
    __forceinline GFile() { SetRefCountMode(1); }
    virtual ~GFile() throw();
};
class GDelegatedFile : public GFile {
public:
    __forceinline GDelegatedFile() throw() { memset(&unk10, 0, sizeof(unk10)); }
    virtual ~GDelegatedFile() throw();
    GFile* unk10;
};
void* __stdcall FUN_00419250(unsigned, unsigned, unsigned) throw();
class GBufferedFile : public GDelegatedFile {
public:
    GBufferedFile();
    virtual ~GBufferedFile() throw();
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    unsigned __int64 unk28;
};
// FUNCTION: 0x0041BDD0
GBufferedFile::GBufferedFile() {
    void* p = FUN_00419250(0x1ff8, 0x20, 0);
    unk18 = 0;
    unk28 = 0;
    unk14 = p;
}



