struct ScaleformHandle { int unk0; unsigned index; char pad8[12]; int unk14; };
struct Cursor { int unk0; ScaleformHandle* handle; };
struct Result { float value; int unk4; unsigned unk8, unkC; int unk10, unk14; };
struct Entry { int unk0; float value; };
struct ScaleformHandleLookup { unsigned lookup(ScaleformHandle*); };
struct State;
void __fastcall FUN_009E3EE0(State*, void*, ScaleformHandle*);
struct {
    char pad0[0x128]; Entry** pages;
    void FUN_009E3EE0(ScaleformHandle*);
    void FUN_009E6D30(ScaleformHandle*, int);
    void FUN_009E73F0(Cursor*, Result*, unsigned);
    void FUN_009E7660(Cursor*, Result*, unsigned);
    void FUN_009E7870(Cursor*, Result*);
    // Processes up to two handles and dispatches the resulting entry.
    // FUNCTION: 0x009E7E90
    __declspec(noinline) void FUN_009E7E90(Cursor* cursor, Result* result) {
        if (cursor && cursor->handle) {
            unsigned index = ((ScaleformHandleLookup*)this)->lookup(cursor->handle);
            result->unkC = result->unk8 = -1;
            unsigned i = 0;
            do {
                if (index == -1) break;
                unsigned clean = index & 0xbfffffff;
                if (pages[clean >> 10][clean & 0x3ff].value < result->value) break;
                if (index & 0x40000000) result->unk8 = clean;
                else result->unkC = index;
                FUN_009E3EE0(cursor->handle);
                index = ((ScaleformHandleLookup*)this)->lookup(cursor->handle);
                ++i;
            } while (i < 2);
            if (cursor->handle->unk14) { FUN_009E7870(cursor, result); return; }
            if (index == -1) {
                if (result->unkC != -1) { index = result->unkC; result->unkC = -1; FUN_009E6D30(cursor->handle, index); }
                else if (result->unk8 != -1) { index = result->unk8; result->unk8 = -1; FUN_009E6D30(cursor->handle, index); }
            }
            if (index & 0x40000000) FUN_009E73F0(cursor, result, index & 0xbfffffff);
            else FUN_009E7660(cursor, result, index);
        }
        result->unk14 = 0;
    }
} instance;

void use(Cursor* c, Result* r) { instance.FUN_009E7E90(c, r); }

