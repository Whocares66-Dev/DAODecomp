#include "ECBase/ECString.h"


class String {
public:
    ECBase::ECString ToLowerAscii();
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void Get2DAHash(GuiMovie* movie, const char* name);
};

unsigned int Crc32Wide(void* data, int length);

__forceinline unsigned HashWide(const ECBase::ECString& s)
{
    unsigned size = s.size();
    void* data = (void*)s.c_str();
    return Crc32Wide(data, size);
}

// FUNCTION: 0x0051EA00
void GuiFSCommand::Get2DAHash(GuiMovie* movie, const char* name)
{
    ECBase::ECString key(name);
    unsigned crc = HashWide(((String*)&key)->ToLowerAscii());
    {
        struct FSValue {
            int type;
            double number;
        };
        FSValue v;
        v.type = 3;
        v.number = (double)crc;
        movie->SetFSCommandReturnValue((int)&v);
    }
}
