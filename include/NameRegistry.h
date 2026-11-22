#pragma once
#include <wchar.h>
#include <windows.h>
#include <new>
namespace std {
class wstring {
public:
 int alloc;
 union { unsigned short buf[8]; unsigned short* ptr; } u;
 unsigned size;
 union { unsigned res; unsigned cap; };
 const unsigned short* c_str() const { return res >= 8 ? u.ptr : u.buf; }
 ~wstring();
};
template<class T> class vector { public: int buf[4]; ~vector(); };
template<> class vector<void*> { public: int buf[4]; void _Tidy() throw(); ~vector() { _Tidy(); } };
}
struct Item { int pad[47]; };
struct Slot { std::wstring name; int pad[3]; };
class NameRegistry {
public:
 class EntryBC { public: int pad0[0x2f]; ~EntryBC(); };
 class Entry44 { public: int pad0[0x11]; ~Entry44(); };
 class Entry40 { public: int pad0[0x10]; ~Entry40(); };
 class Node { public: int pad0[0x20]; ~Node(); };
 class Bucket { public: int pad0[24]; ~Bucket(); };
 struct Block { Bucket items[0x1000]; Block* next; ~Block() {} };
 unsigned HashName(unsigned short* name);
 unsigned HashName(const unsigned short* name);
 unsigned HashName(std::wstring* name);
 int RemoveEntry(int kind, int index);
 void FreeTables();
 ~NameRegistry();
 int pad0;
 union { Slot* slots; void* p4; };
 int pad8[2]; Block* blocks; int pad14; void* p18;
 int pad1c[(0x3c-0x1c)/4];
 std::wstring names0[0x80]; int pad6[2];
 std::vector<void*> v0,v1,v2,v3,v4,v5;
 int pad2[2]; std::vector<void*> v6;
 std::vector<std::wstring> vs7,vs8;
 std::vector<void*> v7,v8,v9,v10,v11;
 std::vector<std::wstring> vs9;
 int pad3[8]; std::wstring w0,w1,w2,w3,w4;
 int pad4[2]; union { void* ptrFF0; unsigned* hashTable; unsigned* table; }; void* ptrFF4;
 int padFF8[(0x1400-0xff8)/4]; void* p1400;
 int pad1404[(0x1428-0x1404)/4]; union { Item* items; void* p1428; };
 int pad142c[(0x143c-0x142c)/4]; Node* arr143c[0x10]; int unk147c; void* p1480;
 int pad1484[2]; std::wstring w14; void* p14a8; void* p14ac;
 int pad14b0[(0x14e8-0x14b0)/4]; std::wstring w15;
 int pad1504[(0x1518-0x1504)/4]; void* p1518; union { std::wstring* names; void* p151c; };
 int pad1520[4]; std::wstring w16; int pad154c; std::wstring w17;
 int pad156c[(0x9dc8-0x156c)/4]; void* ptr9dc8; int pad9dcc[(0x9dfc-0x9dcc)/4];
 std::wstring arr18[0x20]; int padA17c; std::wstring w19; std::vector<std::wstring> vs1a;
};
