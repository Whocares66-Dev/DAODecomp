#pragma once

#include <list>

class Elem16 {
public:
    Elem16(const Elem16& src);
    Elem16& operator=(const Elem16& other);
    std::list<int> list0;  // +0x0 own, 2 files [width from tsv]; also: ? d (used, 25 files), ? a (used, 7 files), ? v (used, 4 files); overlapped by weaker: int x, y +0x4, Elem16 unk8 +0x8
    int d;  // +0xC own, 2 files; also: int cover, area (used, 1 files), int a, b, c, d (used, 1 files), int unk0, unk4, unk8, unkC (used, 1 files)
    int d_10;  // +0x10 used, 4 files [type?]; also: (name already used at another offset)
};
