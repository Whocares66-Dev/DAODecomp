struct Elem { int flag; int pad[3]; };
struct Data { int unk0; int count; Elem elems[1]; };
struct Holder { Data* data; };
namespace GMemory { void __stdcall Free(void*); }
// Marks each entry unused, frees the table, and clears its pointer.
// FUNCTION: 0x00933BA0
void __fastcall FUN_00933BA0(Holder* h)
{
    if (h->data) {
        unsigned c = h->data->count;
        for (unsigned i = 0; i <= c; i++) {
            if (h->data->elems[i].flag != -2)
                h->data->elems[i].flag = -2;
        }
        GMemory::Free(h->data);
        h->data = 0;
    }
}
