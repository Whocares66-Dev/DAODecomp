#include <Fesl/ServerInfo.h>

namespace Fesl {

// Returns the environment override at +0x114 (ServerInfo vftable 0x00AE3368 slot 5).
// FUNCTION: 0x00423E40
int ServerInfo::GetEnvironment() const
{
    return environment;
}

}
