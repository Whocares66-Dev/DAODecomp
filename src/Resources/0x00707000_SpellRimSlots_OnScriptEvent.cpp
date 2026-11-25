struct CDataArrays {
    int GetInteger(int index);
};

namespace SpellRimSlots {
void __cdecl ReleaseById(unsigned int id);
void __cdecl OnScriptEvent(void *event);
}

struct ScriptEvent {
    int pad0[8];
    int type;
};

// FUNCTION: 0x00707000
void __cdecl SpellRimSlots::OnScriptEvent(void *event)
{
    ScriptEvent *e = (ScriptEvent *)event;
    if (e->type == 0x3f0) {
        unsigned int id = ((CDataArrays *)e)->GetInteger(0);
        ReleaseById(id);
    }
}
