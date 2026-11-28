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
    case 0x2714:
        text = "WSAEINTR";
        break;
    case 0x2719:
        text = "WSAEBADF";
        break;
    case 0x271d:
        text = "WSAEACCES";
        break;
    case 0x271e:
        text = "WSAEFAULT";
        break;
    case 0x2726:
        text = "WSAEINVAL";
        break;
    case 0x2728:
        text = "WSAEMFILE";
        break;
    case 0x2733:
        text = "WSAEWOULDBLOCK";
        break;
    case 0x2734:
        text = "WSAEINPROGRESS";
        break;
    case 0x2735:
        text = "WSAEALREADY";
        break;
    case 0x2736:
        text = "WSAENOTSOCK";
        break;
    case 0x2737:
        text = "WSAEDESTADDRREQ";
        break;
    case 0x2738:
        text = "WSAEMSGSIZE";
        break;
    case 0x2739:
        text = "WSAEPROTOTYPE";
        break;
    case 0x273a:
        text = "WSAENOPROTOOPT";
        break;
    case 0x273b:
        text = "WSAEPROTONOSUPPORT";
        break;
    case 0x273c:
        text = "WSAESOCKTNOSUPPORT";
        break;
    case 0x273d:
        text = "WSAEOPNOTSUPP";
        break;
    case 0x273e:
        text = "WSAEPFNOSUPPORT";
        break;
    case 0x273f:
        text = "WSAEAFNOSUPPORT";
        break;
    case 0x2740:
        text = "WSAEADDRINUSE";
        break;
    case 0x2741:
        text = "WSAEADDRNOTAVAIL";
        break;
    case 0x2742:
        text = "WSAENETDOWN";
        break;
    case 0x2743:
        text = "WSAENETUNREACH";
        break;
    case 0x2744:
        text = "WSAENETRESET";
        break;
    case 0x2745:
        text = "WSAECONNABORTED";
        break;
    case 0x2746:
        text = "WSAECONNRESET";
        break;
    case 0x2747:
        text = "WSAENOBUFS";
        break;
    case 0x2748:
        text = "WSAEISCONN";
        break;
    case 0x2749:
        text = "WSAENOTCONN";
        break;
    case 0x274a:
        text = "WSAESHUTDOWN";
        break;
    case 0x274b:
        text = "WSAETOOMANYREFS";
        break;
    case 0x274c:
        text = "WSAETIMEDOUT";
        break;
    case 0x274d:
        text = "WSAECONNREFUSED";
        break;
    case 0x274e:
        text = "WSAELOOP";
        break;
    case 0x274f:
        text = "WSAENAMETOOLONG";
        break;
    case 0x2750:
        text = "WSAEHOSTDOWN";
        break;
    case 0x2751:
        text = "WSAEHOSTUNREACH";
        break;
    case 0x2752:
        text = "WSAENOTEMPTY";
        break;
    case 0x2753:
        text = "WSAEPROCLIM";
        break;
    case 0x2754:
        text = "WSAEUSERS";
        break;
    case 0x2755:
        text = "WSAEDQUOT";
        break;
    case 0x2756:
        text = "WSAESTALE";
        break;
    case 0x2757:
        text = "WSAEREMOTE";
        break;
    case 0x276b:
        text = "WSASYSNOTREADY";
        break;
    case 0x276c:
        text = "WSAVERNOTSUPPORTED";
        break;
    case 0x276d:
        text = "WSANOTINITIALISED";
        break;
    case 0x2775:
        text = "WSAEDISCON";
        break;
    case 0x2776:
        text = "WSAENOMORE";
        break;
    case 0x2777:
        text = "WSAECANCELLED";
        break;
    case 0x2778:
        text = "WSAEINVALIDPROCTABLE";
        break;
    case 0x2779:
        text = "WSAEINVALIDPROVIDER";
        break;
    case 0x277a:
        text = "WSAEPROVIDERFAILEDINIT";
        break;
    case 0x277b:
        text = "WSASYSCALLFAILURE";
        break;
    case 0x277c:
        text = "WSASERVICE_NOT_FOUND";
        break;
    case 0x277d:
        text = "WSATYPE_NOT_FOUND";
        break;
    case 0x277e:
        text = "WSA_E_NO_MORE";
        break;
    case 0x277f:
        text = "WSA_E_CANCELLED";
        break;
    case 0x2780:
        text = "WSAEREFUSED";
        break;
    }
    ECBase::ECString::Format(&text, L"WinSockError: %i (%ls)", error, text.c_str());
}
} // namespace Network
