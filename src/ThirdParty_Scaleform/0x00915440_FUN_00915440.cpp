// Candidate for 0x00915440 FUN_00915440. Check: python tools/daocheck.py <this file>

struct Obj {
    char pad[0x10];
    int id;
};

struct Ent {
    int next;
    int key;
    Obj* obj;
};

struct Table {
    char* data;
    int Find(Obj** p, int key);
};

// FUNCTION: 0x00915440
int Table::Find(Obj** p, int key) {
    int idx = key;
    Ent* e = (Ent*)(this->data + 8 + key * 3 * 4);
    if (e->next == -2 || e->key != key) {
        return -1;
    }
    for (;;) {
        if (e->key == key && e->obj->id == (*p)->id) {
            return idx;
        }
        idx = e->next;
        if (idx == -1) {
            return -1;
        }
        e = (Ent*)(this->data + 8 + idx * 3 * 4);
    }
}
