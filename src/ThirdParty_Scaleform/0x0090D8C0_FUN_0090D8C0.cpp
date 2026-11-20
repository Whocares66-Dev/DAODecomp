class GRefCountBaseImpl { public: void AddRef(); };
class GFxResource { public: void Release(); };
struct PointerArray { void** data; unsigned size; void FUN_00918730(unsigned); void FUN_0090D8C0(void** value); };
// FUNCTION: 0x0090D8C0
void PointerArray::FUN_0090D8C0(void** value) {
    unsigned size = this->size + 1;
    FUN_00918730(size);
    void** slot = this->data + size - 1;
    if (*value) ((GRefCountBaseImpl*)*value)->AddRef();
    if (*slot) ((GFxResource*)*slot)->Release();
    *slot = *value;
}
