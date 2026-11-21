#pragma once

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    char storage[28];

};
}

namespace EC {
class RoomBounds {
public:
    RoomBounds();
    RoomBounds(const float* min, const float* max, const wchar_t* n);
    float minX;  // +0x0 own, 1 files; also: Vector3 mins (used, 1 files), ? minX (used, 4 files), ? data (used, 1 files)
    float minY;  // +0x4 own, 1 files; also: ? minY (used, 4 files), ? b (used, 1 files)
    float minZ;  // +0x8 own, 1 files; also: float minX, minY, minZ (used, 1 files), ? minZ (used, 3 files), ? c (used, 1 files)
    float maxX;  // +0xC own, 1 files; also: Vector3 maxs (used, 1 files), ? maxX (used, 4 files), ? d (used, 1 files)
    float maxY;  // +0x10 own, 1 files; also: ? maxY (used, 4 files), ? e (used, 1 files)
    float maxZ;  // +0x14 own, 1 files; also: float minX, minY, minZ, maxX, maxY, maxZ (used, 3 files), float maxX, maxY, maxZ (used, 1 files), float a,b,c,d,e, f (used, 1 files)
    std::wstring name;  // +0x18 own, 6 files; also: std::wstring label (used, 1 files)
};
}

