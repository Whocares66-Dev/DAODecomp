struct Face { static void FxFree(void*, int); };
void FUN_00A19440(void*, void*);
struct Buffer { void* data; int count; int capacity; void Clear(); };
// FUNCTION: 0x00A194B0
void Buffer::Clear() {
    FUN_00A19440(data, (char*)data + capacity * 0x58);
    Face::FxFree(data, count * 0x58);
    data = 0;
    capacity = 0;
    count = 0;
}
