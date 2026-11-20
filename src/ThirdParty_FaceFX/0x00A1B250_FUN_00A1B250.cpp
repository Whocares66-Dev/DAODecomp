struct FaceArray { int* data; int count; int capacity; void Release(); };
void FUN_00a1ab80(int* begin, int* end);
namespace OC3Ent { namespace Face { void FxFree(void* data, int bytes); } }
// Releases the active FaceFX array storage and resets its fields.
// FUNCTION: 0x00A1B250
void FaceArray::Release() {
    FUN_00a1ab80(data, data + capacity * 5);
    OC3Ent::Face::FxFree(data, count * 20);
    data = 0;
    capacity = 0;
    count = 0;
}
