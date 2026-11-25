#include <string>
#include "ECBase/ECString.h"

namespace ECBase {

}

namespace ECLog {
ECBase::ECString __stdcall GetChannelName(unsigned int id);
extern const wchar_t* s_channelNames[0x30];
}

// FUNCTION: 0x004BF0B0
ECBase::ECString __stdcall ECLog::GetChannelName(unsigned int id)
{
    if (id < 0x30) {
        return ECBase::ECString(s_channelNames[id]);
    }
    ECBase::ECString buf;
    ECBase::ECString::Format(&buf, (unsigned short*)L"%d", id);
    return ECBase::ECString(buf);
}
