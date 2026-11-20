struct KeyData { int unk0; int unk4; int unk8; int unkC; unsigned unk10; void FUN_009808A0(); };
struct Key { KeyData* data; };
struct Entry { int unk0; unsigned char unk4; char pad5[7]; };
struct Table { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct ScaleformTable { Table* table; int FUN_0097C110(Key**, unsigned); bool FUN_0097E140(Key*, unsigned char*); };
// Looks up a key and optionally copies the associated byte.
// FUNCTION: 0x0097E140
bool ScaleformTable::FUN_0097E140(Key* key, unsigned char* out) {
    Key* p;
    if (!key->data->unk8) { p = key; key->data->FUN_009808A0(); } else { p = key; }
    if (table) {
        unsigned hash = key->data->unk10;
        hash &= table->mask;
        int i = FUN_0097C110(&p, hash);
        if (i >= 0) {
            Entry* e = &table->entries[i];
            if (e) {
                if (out) *out = e->unk4;
                return true;
            }
        }
    }
    return false;
}


