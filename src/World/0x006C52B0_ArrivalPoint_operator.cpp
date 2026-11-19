#include <xmmintrin.h>

namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
    ~wstring();
};
}

class CResRef {
public:
    int pad[0x44 / 4];
    void CopyLowered(void* out, void* src);
};

class ArrivalPoint : public CResRef {
public:
    std::wstring areaTag;
    std::wstring waypointTag;
    int flags7C;
    __m128 position;
    __m128 facing;
    void* operator=(void* src);
    ~ArrivalPoint();
};

#pragma pack(push,1)
struct C2 { unsigned char a, b; };
struct C4 { C2 a, b; };
struct C8 { C4 a, b; };
struct C16 { C8 a, b; };
struct C64 { C16 a, b, c, d; };
struct PS { int a[17]; };
#pragma pack(pop)
// FUNCTION: 0x006C52B0
void* ArrivalPoint::operator=(void* src) {
    PS tmp;
    CopyLowered((char*)&tmp + 7, src);
    areaTag = ((ArrivalPoint*)src)->areaTag;
    waypointTag = ((ArrivalPoint*)src)->waypointTag;
    flags7C = ((ArrivalPoint*)src)->flags7C;
    position = ((ArrivalPoint*)src)->position;
    facing = ((ArrivalPoint*)src)->facing;
    return this;
}
