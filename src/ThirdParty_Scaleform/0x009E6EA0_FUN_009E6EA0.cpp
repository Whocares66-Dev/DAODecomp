struct Entry { int a, b, c, d; const char* text; int f; };
struct Link { int unk0; Entry* entry; };
struct Context { char pad0[0x2c]; int offset; Entry* FUN_009E6E40(const char*); void FUN_009E6EA0(Link*, const char*); };

// Updates the entry associated with a nonempty string.
// FUNCTION: 0x009E6EA0
void Context::FUN_009E6EA0(Link* link, const char* text)
{
    if (text[offset]) {
        Entry* e = link->entry;
        if (!e) {
            link->entry = FUN_009E6E40(text);
            return;
        }
        if (e->text != text && e->a) {
            Entry* dest = FUN_009E6E40(text);
            *dest = *link->entry;
            e = link->entry;
            e->a = 0;
            e->b = -1;
            e->c = -1;
            e->d = -1;
            e->f = 0;
            e->text = text;
            return;
        }
        e->text = text;
    }
}





