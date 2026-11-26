#include <string.h>

namespace GUI {
class ScaleformResourceFile {
public:
    virtual ~ScaleformResourceFile();
    virtual void GetFilePath();
    virtual bool IsValid() const;
    virtual void vf0C();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char* buf, int count);
    virtual int Read(unsigned char* buf, int count);
    virtual int SkipBytes(int count);
    virtual int BytesAvailable();
    int pad0[11];
    int unk30;
    int unk34;
};
}

// From src/GUI/0x00522FF0_GUI_ScaleformResourceFile_Read.cpp
// FUNCTION: 0x00522FF0
int GUI::ScaleformResourceFile::Read(unsigned char* buf, int count)
{
    int avail = BytesAvailable();
    if (count >= avail) {
        count = BytesAvailable();
    }
    memcpy(buf, (void*)unk34, count);
    unk34 += count;
    return count;
}

// From src/GUI/0x00523030_GUI_ScaleformResourceFile_SkipBytes.cpp
// FUNCTION: 0x00523030
int GUI::ScaleformResourceFile::SkipBytes(int count)
{
    int avail = BytesAvailable();
    int n = (count < avail) ? count : BytesAvailable();
    unk34 += n;
    return n;
}
