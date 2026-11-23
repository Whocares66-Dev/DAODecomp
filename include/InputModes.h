#pragma once
#include <windows.h>
#include <xutility>
#include "NamedWStringMap.h"
namespace std {
template<class K, class V> class map { public:
 void* _Lbound(const void* key); void* find(void* out, void* key); unsigned erase(void* key); bool insert(const void* name, const V& group); V* operator[](K* key);
 int unk0; void* head;
};
}
class InputModeGroup { public:
 InputModeGroup(); InputModeGroup(const InputModeGroup&); InputModeGroup& operator=(const InputModeGroup&); ~InputModeGroup();
 bool AllowsInput(const std::wstring&); bool BarsInput(const std::wstring&); bool AllowsText(const std::wstring&); bool BarsText(const std::wstring&);
 int pad0[0x22];
};
class InputModes { public:
 class GroupByName { public: GroupByName(InputModeGroup); ~GroupByName(); std::map<std::wstring, InputModeGroup> map; int pad8[(0xb0-8)/4]; };
 InputModes(); static void* Get();
 int* FindName(int*, void*); bool AllowsInput(const std::wstring&); bool AllowsText(const std::wstring&); void Pop(void*); void* GroupAt(void*); void DefineGroup(void*); void Group(void*); void Activate(int*, std::wstring*); void Push(std::wstring*); void Deactivate(int*, void*);
 int* FUN_00890300(int*, InputModes*, int*, const std::pair<const std::wstring, InputModeGroup>&);
 GroupByName groupByName; InputModeGroup* slots[3]; NamedWStringMap map;
};
