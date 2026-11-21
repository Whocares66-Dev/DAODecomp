struct Elem { int flag; int unk4; int unk8; };
struct Data { int unk0; int count; Elem elems[1]; };
struct Holder { Data* data; };
namespace GMemory { void __stdcall Free(void* ptr); }

// Marks every element invalid, frees the array and clears the pointer.
// FUNCTION: 0x0099E960
void __fastcall FUN_0099E960(Holder* h)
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
