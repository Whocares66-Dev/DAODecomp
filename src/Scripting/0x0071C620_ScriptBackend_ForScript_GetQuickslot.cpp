class Map {
public:
    int pad0[5];
    int* FindValue(int* key);
};

class QuickslotSet {
public:
    int pad0[0x14c / 4];
    Map maps[1];
    int pad1[(0x1b0 - 0x160) / 4];
    int count;
};

class ScriptBackend {
public:
    int pad0[0x1b4 / 4];
    QuickslotSet* quickslots;
    int ForScript_GetQuickslot(int key);
};

// FUNCTION: 0x0071C620
int ScriptBackend::ForScript_GetQuickslot(int key)
{
    QuickslotSet* q = quickslots;
    if (q != 0) {
        int idx = q->count;
        Map* m = &q->maps[idx];
        int* p = m->FindValue(&key);
        if (*p != 0) {
            return **(int**)p;
        }
    }
    return 0;
}
