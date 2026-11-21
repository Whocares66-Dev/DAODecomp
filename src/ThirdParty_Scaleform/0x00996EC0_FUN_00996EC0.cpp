struct Entry { unsigned flags; __forceinline unsigned char GetFlag() { return (unsigned char)(flags >> 31); } int unk4; unsigned value; int pad[5]; unsigned unk20; };
struct Array { Entry** data; unsigned size; };
struct ResultArray { int** data; int size; };
struct Result { ResultArray* array; int index; };
class FUN_00987A30_Object { public: Result* Get(Result*, int, int*); };
class ScaleformObject { public: char pad[0x10]; FUN_00987A30_Object* table; char pad14[0x18]; Array entries; bool ProcessFlags(); int FUN_00996EC0(unsigned, unsigned*); };
// Looks up an entry and returns its associated data and type.
// FUNCTION: 0x00996EC0
int ScaleformObject::FUN_00996EC0(unsigned index, unsigned* out)
{
    if (!out) return 0;
    ProcessFlags();
    Array* a = &entries;
    if (a && index < a->size && (int)index >= 0) {
        Entry* e = a->data[index];
        unsigned key;
        if (e->GetFlag() & 1) {
            key = e->value & 0xffffff;
            if (key == 0xffffff) key = -1;
        } else key = e->value;
        int distance = 0;
        Result r;
        table->Get(&r, key, &distance);
        if (r.array && r.index >= 0 && r.index < r.array->size) {
            e = a->data[index];
            *out = (e->GetFlag() & 1) ? *((unsigned char*)&e->value + 3) : e->unk20;
            return *r.array->data[r.index] + distance * 2;
        }
    }
    return 0;
}



