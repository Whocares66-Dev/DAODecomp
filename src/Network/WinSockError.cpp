#include <winsock2.h>
#include "ECBase/ECString.h"

namespace Network
{
// FUNCTION: 0x00A44410
void __cdecl FormatLastWinSockError()
{
    ECBase::ECString text("No Error");
    int error = WSAGetLastError();
    switch (error)
    {
    case WSAEINTR:
        text = "WSAEINTR";
        break;
    case WSAEBADF:
        text = "WSAEBADF";
        break;
    case WSAEACCES:
        text = "WSAEACCES";
        break;
    case WSAEFAULT:
        text = "WSAEFAULT";
        break;
    case WSAEINVAL:
        text = "WSAEINVAL";
        break;
    case WSAEMFILE:
        text = "WSAEMFILE";
        break;
    case WSAEWOULDBLOCK:
        text = "WSAEWOULDBLOCK";
        break;
    case WSAEINPROGRESS:
        text = "WSAEINPROGRESS";
        break;
    case WSAEALREADY:
        text = "WSAEALREADY";
        break;
    case WSAENOTSOCK:
        text = "WSAENOTSOCK";
        break;
    case WSAEDESTADDRREQ:
        text = "WSAEDESTADDRREQ";
        break;
    case WSAEMSGSIZE:
        text = "WSAEMSGSIZE";
        break;
    case WSAEPROTOTYPE:
        text = "WSAEPROTOTYPE";
        break;
    case WSAENOPROTOOPT:
        text = "WSAENOPROTOOPT";
        break;
    case WSAEPROTONOSUPPORT:
        text = "WSAEPROTONOSUPPORT";
        break;
    case WSAESOCKTNOSUPPORT:
        text = "WSAESOCKTNOSUPPORT";
        break;
    case WSAEOPNOTSUPP:
        text = "WSAEOPNOTSUPP";
        break;
    case WSAEPFNOSUPPORT:
        text = "WSAEPFNOSUPPORT";
        break;
    case WSAEAFNOSUPPORT:
        text = "WSAEAFNOSUPPORT";
        break;
    case WSAEADDRINUSE:
        text = "WSAEADDRINUSE";
        break;
    case WSAEADDRNOTAVAIL:
        text = "WSAEADDRNOTAVAIL";
        break;
    case WSAENETDOWN:
        text = "WSAENETDOWN";
        break;
    case WSAENETUNREACH:
        text = "WSAENETUNREACH";
        break;
    case WSAENETRESET:
        text = "WSAENETRESET";
        break;
    case WSAECONNABORTED:
        text = "WSAECONNABORTED";
        break;
    case WSAECONNRESET:
        text = "WSAECONNRESET";
        break;
    case WSAENOBUFS:
        text = "WSAENOBUFS";
        break;
    case WSAEISCONN:
        text = "WSAEISCONN";
        break;
    case WSAENOTCONN:
        text = "WSAENOTCONN";
        break;
    case WSAESHUTDOWN:
        text = "WSAESHUTDOWN";
        break;
    case WSAETOOMANYREFS:
        text = "WSAETOOMANYREFS";
        break;
    case WSAETIMEDOUT:
        text = "WSAETIMEDOUT";
        break;
    case WSAECONNREFUSED:
        text = "WSAECONNREFUSED";
        break;
    case WSAELOOP:
        text = "WSAELOOP";
        break;
    case WSAENAMETOOLONG:
        text = "WSAENAMETOOLONG";
        break;
    case WSAEHOSTDOWN:
        text = "WSAEHOSTDOWN";
        break;
    case WSAEHOSTUNREACH:
        text = "WSAEHOSTUNREACH";
        break;
    case WSAENOTEMPTY:
        text = "WSAENOTEMPTY";
        break;
    case WSAEPROCLIM:
        text = "WSAEPROCLIM";
        break;
    case WSAEUSERS:
        text = "WSAEUSERS";
        break;
    case WSAEDQUOT:
        text = "WSAEDQUOT";
        break;
    case WSAESTALE:
        text = "WSAESTALE";
        break;
    case WSAEREMOTE:
        text = "WSAEREMOTE";
        break;
    case WSASYSNOTREADY:
        text = "WSASYSNOTREADY";
        break;
    case WSAVERNOTSUPPORTED:
        text = "WSAVERNOTSUPPORTED";
        break;
    case WSANOTINITIALISED:
        text = "WSANOTINITIALISED";
        break;
    case WSAEDISCON:
        text = "WSAEDISCON";
        break;
    case WSAENOMORE:
        text = "WSAENOMORE";
        break;
    case WSAECANCELLED:
        text = "WSAECANCELLED";
        break;
    case WSAEINVALIDPROCTABLE:
        text = "WSAEINVALIDPROCTABLE";
        break;
    case WSAEINVALIDPROVIDER:
        text = "WSAEINVALIDPROVIDER";
        break;
    case WSAEPROVIDERFAILEDINIT:
        text = "WSAEPROVIDERFAILEDINIT";
        break;
    case WSASYSCALLFAILURE:
        text = "WSASYSCALLFAILURE";
        break;
    case WSASERVICE_NOT_FOUND:
        text = "WSASERVICE_NOT_FOUND";
        break;
    case WSATYPE_NOT_FOUND:
        text = "WSATYPE_NOT_FOUND";
        break;
    case WSA_E_NO_MORE:
        text = "WSA_E_NO_MORE";
        break;
    case WSA_E_CANCELLED:
        text = "WSA_E_CANCELLED";
        break;
    case WSAEREFUSED:
        text = "WSAEREFUSED";
        break;
    }
    ECBase::ECString::Format(&text, L"WinSockError: %i (%ls)", error, text.c_str());
}
} // namespace Network
