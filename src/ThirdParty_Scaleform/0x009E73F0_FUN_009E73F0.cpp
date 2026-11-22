struct Entry;
struct Cursor { Entry* entry; unsigned index, previous, older; const char* text; int f; };
struct Node { int pad[10]; const char* text; };
struct Link { Node* node; Cursor* entry; unsigned value; };
struct State { int unk0; const char* text; unsigned value; unsigned last; unsigned first; unsigned count; unsigned parent; };
struct Context {
    char pad0[0x2c]; int offset; char pad30[0x11c]; Link* links;
    Cursor* FUN_009E6E40(const char*);
    void FUN_009E6EA0(Link*, const char*);
    void FUN_009E6D30(Cursor*, int);
    void FUN_009E73F0(Link*, State*, unsigned);
};
// Updates a sequence of links and their cursor histories.
// FUNCTION: 0x009E73F0
void Context::FUN_009E73F0(Link* link, State* __restrict state, unsigned value)
{
    struct Range { Link* parent; Cursor* p; int unused; unsigned first; unsigned count; unsigned last; int unused2, unused3; unsigned right; const char* text; bool initial; } range;
    range.parent = state->parent == -1 ? link : &links[state->parent];
    range.count = state->count;
    range.first = state->first;
    unsigned initialLeft = state->value;
    range.last = state->last;
    range.right = links[range.first].value;
    range.text = state->text;
    const char* oldText = link->entry->text;
    range.initial = true;
    Cursor* saved = FUN_009E6E40(0);
    *saved = *link->entry;
    Cursor* e = link->entry;
    e->index = -1; e->previous = -1; e->older = -1;
    e->entry = 0; e->text = oldText; e->f = 0;
    unsigned left = initialLeft;
    do {
        if (range.count) {
          if (left != range.right) {
            FUN_009E6EA0(link, oldText);
            range.p = link->entry;
            if (value != -1) {
                FUN_009E6D30(range.p, value | 0x40000000);
                FUN_009E6D30(range.p, value & 0xbfffffff);
            }
            range.p = link->entry;
            if (left != -1) FUN_009E6D30(range.p, left | 0x40000000);
            if (range.right != -1) FUN_009E6D30(range.p, range.right & 0xbfffffff);
          }
        } else {
            link->entry = saved;
            if (left != -1) FUN_009E6D30(saved, left | 0x40000000);
            if (range.right != -1) FUN_009E6D30(saved, range.right & 0xbfffffff);
        }
        if (range.text != oldText || !link->entry) {
            if (!range.text[offset]) link->entry = 0;
            else {
                if (range.initial) link = range.parent;
                FUN_009E6EA0(link, range.text);
                Cursor* p = link->entry;
                if (left != -1) FUN_009E6D30(p, left | 0x40000000);
                if (range.right != -1) FUN_009E6D30(p, range.right & 0xbfffffff);
            }
        }
        range.initial = false;
        if (!range.count) { state->count = 0; return; }
        --range.count;
        unsigned index = range.first++;
        link = &links[index];
        left = range.right;
        if (range.count) range.right = links[range.first].value;
        else range.right = range.last;
        range.text = link->node->text;
    } while (true);
}
