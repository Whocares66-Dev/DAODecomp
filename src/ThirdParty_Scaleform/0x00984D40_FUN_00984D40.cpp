struct Entry { int unk0; int unk4; unsigned char unk8[16]; };
struct Record { int unk0; int flags; int unk8; Entry entries[1]; };
struct Output { void FUN_00983480(const unsigned char*); };
struct Object {
    Record* record;
    int FUN_00984160(void*, int);
    bool FUN_00984D40(void* key, Output* out);
};

// Looks up key in the record table; on hit copies the entry's 16-byte key part to out and its flag byte to out+1.
// FUNCTION: 0x00984D40
bool Object::FUN_00984D40(void* key, Output* out) {
    Record* r = record;
    if (r) {
        int index = FUN_00984160(key, r->flags & ((int*)key)[1]);
        if (index >= 0) {
            Entry* entry = &r->entries[index];
            if (entry) {
                if (out) {
                    unsigned char* p = (unsigned char*)&entry->unk4;
                    out->FUN_00983480(p);
                    ((unsigned char*)out)[1] = p[1];
                }
                return true;
            }
        }
    }
    return false;
}
