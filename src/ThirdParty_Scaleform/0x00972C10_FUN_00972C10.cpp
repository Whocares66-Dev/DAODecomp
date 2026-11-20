struct Elem { int flag; int pad[6]; };
struct Data { int unk0; int count; Elem elems[1]; };
struct Holder { Data* data; };
void __stdcall GMemory_Free(void* ptr);

// Marks every element invalid, frees the array and clears the pointer.
// FUNCTION: 0x00972C10
void __fastcall FUN_00972C10(Holder* h)
{
    if (h->data) {
        unsigned c = h->data->count;
        for (unsigned i = 0; i <= c; i++) {
            if (h->data->elems[i].flag != -2)
                h->data->elems[i].flag = -2;
        }
        GMemory_Free(h->data);
        h->data = 0;
    }
}
