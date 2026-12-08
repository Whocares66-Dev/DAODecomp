// TOOLCHAIN: rtm
#include "DirtySDK/Socket.h"
#include "ProtoName.h"

namespace DirtySDK
{

// FUNCTION: 0x00447F50
SocketLookupRec *__cdecl ProtoNameAsync(const char *name, int timeout)
{
    return SocketLookup(name, timeout);
}

} // namespace DirtySDK
