#include "../../include/InputModes.h"

extern InputModes* g_inputModes;

// From src/Input/0x0088EDE0_InputModes_AllowsInput.cpp
// FUNCTION: 0x0088EDE0
bool InputModes::AllowsInput(unsigned int* input) {
 volatile bool found = false;
 unsigned i=0;
 InputModeGroup** slot = slots;
 for (; i<3; ++i, ++slot) {
  if ((*slot)) {
   if (!(const bool&)found) {
    bool result = (*slot)->AllowsInput(input);
    found = false;
    if (result) found = true;
   } else found = true;
   if ((unsigned char)(*slot)->BarsInput(input)) return false;
  }
 }

 WStringMap<void*>::Iterator iter;
 for (map.Begin(iter); iter.valid; map.Next(iter)) {
  if (!(const bool&)found) {
   bool result = static_cast<InputModeGroup*>(map.Value(iter))->AllowsInput(input);
   found = false;
   if (result) found = true;
  } else found = true;
  if ((unsigned char)static_cast<InputModeGroup*>(map.Value(iter))->BarsInput(input)) return false;
 }
 return found;
}

// From src/Input/0x0088F430_InputModes_AllowsText.cpp
// FUNCTION: 0x0088F430
bool InputModes::AllowsText(const ECBase::ECString& text) {
 volatile bool found = false;
 unsigned i=0;
 InputModeGroup** slot = slots;
 for (; i<3; ++i, ++slot) {
  if ((*slot)) {
   if (!(const bool&)found) {
    unsigned char result = (unsigned char)(*slot)->AllowsText(text);
    found = false;
    if (result) found = true;
   } else found = true;
   if ((unsigned char)(*slot)->BarsText(text)) return false;
  }
 }

 WStringMap<void*>::Iterator iter;
 for (map.Begin(iter); iter.valid; map.Next(iter)) {
  if (!(const bool&)found) {
   unsigned char result = (unsigned char)static_cast<InputModeGroup*>(map.Value(iter))->AllowsText(text);
   found = false;
   if (result) found = true;
  } else found = true;
  if ((unsigned char)static_cast<InputModeGroup*>(map.Value(iter))->BarsText(text)) return false;
 }
 return found;
}

// From src/Input/0x0088F8B0_InputModes_Pop.cpp
// FUNCTION: 0x0088F8B0
void InputModes::Pop(const ECBase::ECString& name)
{
    if (groupByName.map.find(name) != groupByName.map.end()) {
        if (map.map.find(name) != map.map.end()) {
            map.map.erase(name);
        }
    }
}

// From src/Input/0x00890AE0_InputModes_DefineGroup.cpp
// FUNCTION: 0x00890AE0
void InputModes::DefineGroup(const ECBase::ECString& name)
{
    if (groupByName.map.find(name) == groupByName.map.end()) {
        groupByName.Insert(name, InputModeGroup());
    }
}

// From src/Input/0x00890C60_InputModes_Group.cpp
// FUNCTION: 0x00890C60
InputModeGroup& InputModes::Group(const ECBase::ECString& name)
{
    bool defined = groupByName.map.find(name) != groupByName.map.end();
    (void)defined;
    return groupByName.map[name];
}

// From src/Input/0x00890CA0_InputModes_Activate.cpp
// FUNCTION: 0x00890CA0
void InputModes::Activate(int* slot, const ECBase::ECString& name)
{
    GroupByName::Map::iterator groupsEnd = groupByName.map.end();
    if (groupByName.map.find(name) != groupsEnd) {
        WStringMap<void*>::Map::iterator pushedEnd = map.map.end();
        if (map.map.find(name) == pushedEnd) {
            InputModeGroup* group = &groupByName.map[name];
            if (slots[*slot] != group) {
                slots[*slot] = &groupByName.map[name];
            }
        }
    }
}

// From src/Input/0x00890D40_InputModes_Push.cpp
// FUNCTION: 0x00890D40
void InputModes::Push(const ECBase::ECString* name)
{
    if (groupByName.map.find(*name) != groupByName.map.end()) {
        InputModeGroup* group = &groupByName.map[*name];
        for (unsigned i = 0; i < 3; ++i) {
            if (slots[i] == group) {
                return;
            }
        }
        map.map[*name] = group;
    }
}

// From src/Input/0x00890DB0_InputModes_Deactivate.cpp
// FUNCTION: 0x00890DB0
void InputModes::Deactivate(int* slot, const ECBase::ECString& name)
{
    GroupByName::Map::iterator end = groupByName.map.end();
    if (groupByName.map.find(name) != end) {
        InputModeGroup* group = &groupByName.map[name];
        if (slots[*slot] == group) {
            slots[*slot] = 0;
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
InputModes* InputModes::Get()
{
    if (g_inputModes == 0) {
        g_inputModes = new InputModes();
    }
    return g_inputModes;
}
