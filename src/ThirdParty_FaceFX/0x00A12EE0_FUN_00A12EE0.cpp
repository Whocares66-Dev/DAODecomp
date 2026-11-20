namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct ArrayLike { float* ptr; int pad; unsigned size; };
struct Destination { float* ptr; unsigned size; unsigned used; Destination* Copy(const ArrayLike*); };
// Allocates and copies the source array elements.
// FUNCTION: 0x00A12EE0
Destination* Destination::Copy(const ArrayLike* src) {
    unsigned count = src->size;
    float* data;
    if (count == 0) data = 0; else data = (float*)OC3Ent::Face::FxAlloc(count * 4);
    ptr = data; size = count; used = 0;
    for (; used < src->size;) {
        {
            float* out = ptr + used;
            if (out != 0) *out = *(float*)((char*)src->ptr + used * 4);
            used += 1;
        }
    }
    return this;
}
