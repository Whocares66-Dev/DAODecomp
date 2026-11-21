#include "../../include/CombatAnimPicker.h"
class ECMemory {
public:
 static void operator_delete(void* p);
};
// FUNCTION: 0x007AAA50
CombatAnimPicker::CombatAnimPicker() {}
// FUNCTION: 0x007AAAD0
CombatAnimPicker::~CombatAnimPicker()
{
    CombatAnimPickerMap* m = &lastPickByAttacker;
    void* h = m->head;
    int first = *(int*)h;
    CombatAnimPickerTemp t;
    m->FUN_007A7EC0(&t, m, first, m, h);
    void* old = m->head;
    ECMemory::operator_delete(old);
    m->head = 0;
    m->size = 0;
}
