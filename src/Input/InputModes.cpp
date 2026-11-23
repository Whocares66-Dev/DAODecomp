#include "../../include/InputModes.h"




struct InputModeNode {
    int pad0[4];
    union {
        wchar_t inlineBuf[8];
        wchar_t* ptr;
    } key;
    unsigned len;
    unsigned cap;
};


extern void* g_inputModes;

// From src/Input/0x0088ECA0_InputModes_FindName.cpp
// FUNCTION: 0x0088ECA0
int* InputModes::FindName(int* out, void* rawName)

{
    std::wstring* name = (std::wstring*)rawName;
    int A[2];
    A[1] = (int)groupByName.map._Lbound(name);
    if (this == 0) {
        _invalid_parameter_noinfo();
    }
    A[0] = (int)this;
    InputModeNode* it = (InputModeNode*)A[1];
    int* src = 0;
    if (it != (InputModeNode*)groupByName.map.head) {
        unsigned itLen = it->len;
        const wchar_t* key = (it->cap >= 8) ? it->key.ptr : (const wchar_t*)&it->key;
        if (name->compare(0, name->len, key, itLen) >= 0) {
            src = A;
        }
    }
    if (src == 0) {
        int B[2];
        B[1] = (int)groupByName.map.head;
        B[0] = (int)this;
        src = B;
    }
    out[0] = src[0];
    out[1] = src[1];
    return out;
}

// From src/Input/0x0088EDE0_InputModes_AllowsInput.cpp
// FUNCTION: 0x0088EDE0
bool InputModes::AllowsInput(const std::wstring& text) {
 volatile bool found = false;
 unsigned i=0;
 InputModeGroup** slot = slots;
 for (; i<3; ++i, ++slot) {
  if ((*slot)) {
   if (!(const bool&)found) {
    bool result = (*slot)->AllowsInput(text);
    found = false;
    if (result) found = true;
   } else found = true;
   if ((*slot)->BarsInput(text)) return false;
  }
 }

 NamedWStringMap::Iterator iter;
 for (map.Begin(iter); iter.valid; map.Next(iter)) {
  if (!(const bool&)found) {
   bool result = static_cast<InputModeGroup*>(map.Value(iter))->AllowsInput(text);
   found = false;
   if (result) found = true;
  } else found = true;
  if (static_cast<InputModeGroup*>(map.Value(iter))->BarsInput(text)) return false;
 }
 return found;
}

// From src/Input/0x0088F430_InputModes_AllowsText.cpp
// FUNCTION: 0x0088F430
bool InputModes::AllowsText(const std::wstring& text) {
 volatile bool found = false;
 unsigned i=0;
 InputModeGroup** slot = slots;
 for (; i<3; ++i, ++slot) {
  if ((*slot)) {
   if (!(const bool&)found) {
    bool result = (*slot)->AllowsText(text);
    found = false;
    if (result) found = true;
   } else found = true;
   if ((*slot)->BarsText(text)) return false;
  }
 }

 NamedWStringMap::Iterator iter;
 for (map.Begin(iter); iter.valid; map.Next(iter)) {
  if (!(const bool&)found) {
   bool result = static_cast<InputModeGroup*>(map.Value(iter))->AllowsText(text);
   found = false;
   if (result) found = true;
  } else found = true;
  if (static_cast<InputModeGroup*>(map.Value(iter))->BarsText(text)) return false;
 }
 return found;
}

// From src/Input/0x0088F8B0_InputModes_Pop.cpp
// FUNCTION: 0x0088F8B0
void InputModes::Pop(void* name)
{
    void* head = groupByName.map.head;
    int out[2];
    int* p = FindName(out, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != (int)head) {
        void* head2 = ((std::map<std::wstring, void*>*)&map)->head;
        int* q = (int*)((std::map<std::wstring, void*>*)&map)->find(out, name);
        if (*q == 0 || *q != (int)&map) {
            _invalid_parameter_noinfo();
        }
        if (q[1] != (int)head2) {
            ((std::map<std::wstring, void*>*)&map)->erase(name);
        }
    }
}

// From src/Input/0x008909D0_InputModes_GroupAt.cpp
// FUNCTION: 0x008909D0
void* InputModes::GroupAt(void* name)
{
    int* it = (int*)groupByName.map._Lbound(name);
    if (this == 0) {
        _invalid_parameter_noinfo();
    }
    InputModes* self = this;
    if (it != (int*)groupByName.map.head) {
        unsigned klen = (unsigned)it[8];
        unsigned cap = (unsigned)it[9];
        const wchar_t* key = (cap >= 8) ? *(const wchar_t**)(it + 4) : (const wchar_t*)(it + 4);
        if (((std::wstring*)name)->compare(0, ((std::wstring*)name)->len, key, klen) >= 0) {
            goto found;
        }
    }
    {
        int out[2];
        int* r;
        self = (InputModes*)(r = FUN_00890300(out, self, it, std::pair<const std::wstring, InputModeGroup>(*static_cast<const std::wstring*>(name), InputModeGroup())))[0], it = (int*)r[1];
    }
found:
    if (self == 0) {
        _invalid_parameter_noinfo();
    }
    if (it == (int*)self->groupByName.map.head) {
        _invalid_parameter_noinfo();
    }
    return (char*)it + 0x28;
}

// From src/Input/0x00890AE0_InputModes_DefineGroup.cpp
// FUNCTION: 0x00890AE0
void InputModes::DefineGroup(void* name)
{
    void* head = groupByName.map.head;
    int out[2];
    int* p = FindName(out, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] == (int)head) {
        groupByName.map.insert(name, InputModeGroup());
    }
}

// From src/Input/0x00890C60_InputModes_Group.cpp
// FUNCTION: 0x00890C60
void InputModes::Group(void* name)
{
    if (this == 0) {
        _invalid_parameter_noinfo();
    }
    int local[2];
    int* p = FindName((int*)local, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    GroupAt(name);
}

// From src/Input/0x00890CA0_InputModes_Activate.cpp
// FUNCTION: 0x00890CA0
void InputModes::Activate(int* slot, std::wstring* name)
{
    int* p;
    int local[2];
    int iVar1 = (int)groupByName.map.head;
    p = FindName(local, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != iVar1) {
        std::map<std::wstring, void*>* groupMap = (std::map<std::wstring, void*>*)&map;
        local[1] = (int)groupMap->head;
        int out[2];
        int* q = (int*)groupMap->find(out, name);
        if (*q == 0 || *q != (int)groupMap) {
            _invalid_parameter_noinfo();
        }
        int head = *(volatile int*)&local[1];
        if (q[1] == head) {
            void* g = GroupAt(name);
            if (*(void**)((char*)this + *slot * 4 + 0xb0) != g) {
                g = GroupAt(name);
                *(void**)((char*)this + *slot * 4 + 0xb0) = g;
            }
        }
    }
}

// From src/Input/0x00890D40_InputModes_Push.cpp
// FUNCTION: 0x00890D40
void InputModes::Push(std::wstring* name)
{
    std::wstring* n = name;
    int head = (int)groupByName.map.head;
    int local[2];
    int* p = FindName(local, n);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != head) {
        void* g = GroupAt(n);
        unsigned i = 0;
        int* s = (int*)slots;
        do {
            if (*s == (int)g) {
                return;
            }
            i = i + 1;
            s = s + 1;
        } while (i < 3);
        void** e = (*(std::map<std::wstring, void*>*)&map)[name];
        *e = g;
    }
}

// From src/Input/0x00890DB0_InputModes_Deactivate.cpp
// FUNCTION: 0x00890DB0
void InputModes::Deactivate(int* slot, void* name)
{
    int iVar1 = (int)groupByName.map.head;
    int local[2];
    int* p = FindName((int*)local, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != iVar1) {
        void* g = GroupAt(name);
        if (*(void**)((char*)this + *slot * 4 + 0xb0) == g) {
            *(void**)((char*)this + *slot * 4 + 0xb0) = 0;
        }
    }
}

// From src/Input/0x00890F90_InputModes_InputModes.cpp
// FUNCTION: 0x00890F90
InputModes::InputModes()
    : groupByName(InputModeGroup()), map(0)
{
    slots[0] = 0;
    slots[1] = 0;
    slots[2] = 0;
}

// From src/Input/0x00891010_InputModes_Get.cpp
// FUNCTION: 0x00891010
void* InputModes::Get()
{
    if (g_inputModes == 0) {
        g_inputModes = new InputModes();
    }
    return g_inputModes;
}
