#include <windows.h>
class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int mode);
};

// FUNCTION: 0x00419040
bool GRefCountBaseImpl::SetRefCountMode(unsigned int mode)
{
    if (unk8 == 0xbf0dc4)
        return false;
    switch (mode) {
    case 1:
        unk8 = 0xbf0dd4;
        return true;
    case 0:
        unk8 = 0xbf0dcc;
        return true;
    }
    return false;
}
