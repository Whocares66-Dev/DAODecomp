// Forwards the backing allocation and then frees it, clearing all three fields.
void FUN_00A133A0(void* begin, void* end);
namespace OC3Ent { class Face { public: static void FxFree(void* ptr, int bytes); }; }

struct FUN_00A13940
{
    int* data;
    int count;
    int capacity;

    void Clear();
};

// FUNCTION: 0x00A13940
void FUN_00A13940::Clear()
{
    FUN_00A133A0(data, data + capacity * 3);
    OC3Ent::Face::FxFree(data, count * 12);
    data = 0;
    capacity = 0;
    count = 0;
}
