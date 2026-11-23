#include "ECBase/ECString.h"

class ClientAIMaster {
public:
    char pad0[0x2c];
    ECBase::ECString scriptNames;
    void AppendCommaText(void* text);
};

// FUNCTION: 0x006D3970
void ClientAIMaster::AppendCommaText(void* text)
{
    scriptNames = (scriptNames + *(ECBase::ECString*)text) + L",";
}
