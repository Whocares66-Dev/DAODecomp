struct StringData { unsigned length; int unk4; int unk8; unsigned char text[1]; };
struct RCPtr { StringData* p; void Assign(const RCPtr&); };
struct Value { RCPtr ptr; float number; int unk8; };
struct Pair { RCPtr* key; Value* value; };
struct Entry { RCPtr key; Value value; int unk10; };
struct TableData { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct Table { TableData* data; int FUN_0090DC80(const Pair*, unsigned); void FUN_0090E200(const Pair*, unsigned); void FUN_0090E3C0(const Pair*); };
struct HashInput { const unsigned char* text; unsigned len; };
unsigned __stdcall FUN_0090F100(HashInput, unsigned);
__forceinline unsigned Hash(const unsigned char* text, unsigned len) { HashInput input; input.len = len; input.text = text; return FUN_0090F100(input, 0x1505); }
// Hashes the key and updates an existing entry or inserts a new one.
// FUNCTION: 0x0090E3C0
void Table::FUN_0090E3C0(const Pair* pair) {
    StringData* s = pair->key->p;
    unsigned len = s->length & 0x7fffffff;
    const unsigned char* text = s->text;
    unsigned hash = Hash(text, len);
    if (data) {
        unsigned bucket = data->mask & hash;
        int i = FUN_0090DC80(pair, bucket);
        if (i >= 0) {
            Entry* entry = &data->entries[i];
            entry->key.Assign(*pair->key);
            Value* value = pair->value;
            Value* dest = &entry->value;
            dest->ptr.Assign(value->ptr);
            dest->number = value->number;
            dest->unk8 = value->unk8;
            return;
        }
    }
    FUN_0090E200(pair, hash);
}


