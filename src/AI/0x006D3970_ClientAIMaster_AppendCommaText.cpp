#include "ClientAIMaster.h"
#include "ECBase/ECString.h"


// FUNCTION: 0x006D3970
void ClientAIMaster::AppendCommaText(void* text)
{
    scriptNames = (scriptNames + *(ECBase::ECString*)text) + L",";
}
