#pragma once

#include "VC8StringOperations.h"
#include <map>
#include <vector>

namespace FMOD { class EventProject; }

namespace EclipsePrivate {
template<class T>
struct ContentBankMap : std::map<int, T> {
    ContentBankMap() : unk10(0) {}

    int unk0C;
    unsigned unk10;
};

class CContentBank {
public:
    CContentBank();
    virtual ~CContentBank();
    virtual bool Load();
    virtual bool PrecacheGroup(void* group, bool precache);
    virtual bool Precache(bool precache);
    virtual unsigned GetMemoryUsedKB();
    virtual bool GetGroupProperty(std::wstring* group, std::wstring* property, int* value);

    std::wstring name;  // +0x04
    int unk20;
    ContentBankMap<std::vector<void*>*> tree1;  // +0x24
    ContentBankMap<int> tree2;                  // +0x38
    FMOD::EventProject* handle;  // +0x4c, the bank's FMOD event project, loaded by CContentBank_FMOD
};

typedef char CContentBank_size_check[sizeof(CContentBank) == 0x50 ? 1 : -1];
}
