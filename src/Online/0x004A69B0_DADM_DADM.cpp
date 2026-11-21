#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring() throw();
    int unk[7];
};

template<class T>
class vector {
public:
    explicit vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk[4];
};
}

namespace std {
template<class T> class deque {
public:
    __forceinline deque() : unk4(0), unk8(0), unkC(0), unk10(0) {}
    ~deque() throw();
    int unk0, unk4, unk8, unkC, unk10;
};
}
__forceinline DWORD ClampPort(DWORD x, DWORD lo, DWORD hi) { return min(max(x, lo), hi); }
class DADM {
public:
    std::wstring unk0;
    int unk1C;
    unsigned char unk20, unk21;
    unsigned int heartBeatSocket;
    int pad28[4];
    int unk38;
    int pad3C[(0x14c-0x3c)/4];
    unsigned int unk14C;
    unsigned char unk150;
    unsigned char pad151[3];
    int unk154;
    unsigned char unk158, unk159, unk15a, unk15b, unk15c, active15d, unk15E, unk15F;
    unsigned char unk160, unk161, unk162, unk163, unk164;
    unsigned char pad165[3];
    std::deque<unsigned int> queue;
    unsigned int tcpPort, udpPort;
    int unk184, unk188;
    std::vector<unsigned int> listA, listB, listC;
    DADM();
};

// FUNCTION: 0x004A69B0
DADM::DADM() : unk1C(1), unk21(0), heartBeatSocket(-1), unk14C(0), unk150(0), unk158(0), unk159(0), unk15a(1), unk15b(1), unk15c(0), active15d(1), unk15E(0), unk160(0), unk161(0), unk162(0), unk163(0), unk164(0), tcpPort(8000), udpPort(8001), unk184(0), unk188(0)
{
    DWORD size; DWORD type; HKEY key; DWORD tcp; DWORD udp;
    unk38 = 0x10;
    type = 4;
    size = 4;
    LONG r1;
    LONG r2;
    if (RegOpenKeyExW((HKEY)0x80000002, L"SOFTWARE\\BioWare\\Dragon Age", 0, 1, &key) == 0) {
        r1 = RegQueryValueExW(key, L"DAUGameTCPPort", 0, &type, (LPBYTE)&tcp, &size);
        r2 = RegQueryValueExW(key, L"DAUGameUDPPort", 0, &type, (LPBYTE)&udp, &size);
        RegCloseKey(key);
        if (r1 == 0) {
            tcpPort = ClampPort(tcp, 1, 65535);
        }
        if (r2 == 0) {
            udpPort = ClampPort(udp, 1, 65535);
        }
    }
}

