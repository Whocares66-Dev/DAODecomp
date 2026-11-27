#include "Console/Console.h"

static __forceinline void BeginStrings(Map<int, void*>& strings, Map<int, void*>::Iterator& it)
{
    if (strings.entries.size() == 0) {
        it.valid = false;
    } else {
        it.it = strings.entries.begin();
        it.valid = true;
    }
}

// FUNCTION: 0x008435F0
void Console::Console::ExpireStrings()
{
    if (unk114 == 0) {
        unk114 = new EC::ITimer();
        unk114->Update(0.0f);
    }
    unk114->Update(0.0f);
    float dt = unk114->GetDeltaSeconds();

    Map<int, void*>::Iterator it;
    BeginStrings(treeA, it);
    while (it.valid) {
        ConsoleString* s = (ConsoleString*)treeA.Value(it);
        if (s != 0 && !s->Update(dt)) {
            delete s;
            int key = treeA.Key(it);
            treeA.entries[key] = 0;
        }
        treeA.Next(it);
    }

    treeB.Begin(it);
    while (it.valid) {
        ConsoleString* s = (ConsoleString*)treeB.Value(it);
        if (s != 0 && !s->Update(dt)) {
            delete s;
            int key = treeB.Key(it);
            treeB.entries[key] = 0;
        }
        treeB.Next(it);
    }

    for (unsigned int i = 0; i < unk58.size(); ++i) {
        ConsoleString* s = unk58[i];
        if (s != 0 && !s->Update(dt)) {
            void* data = unk68[i];
            unk68.RemoveAt(i);
            unk58.RemoveAt(i);
            ::operator delete(data);
            delete s;
        }
    }
}
