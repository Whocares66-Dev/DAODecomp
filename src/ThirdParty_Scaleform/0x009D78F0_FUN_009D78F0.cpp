struct Elem { int flag; int pad[4]; };
struct Data { int unk0; int count; Elem elems[1]; };
struct Holder { Data* data; };
namespace GMemory { void __stdcall Free(void* ptr); }

// Marks every element invalid, frees the array and clears the pointer.
// FUNCTION: 0x009D78F0
void __fastcall FUN_009D78F0(Holder* h)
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
