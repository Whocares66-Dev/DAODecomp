class GArrayDataBase { public: unsigned int* data; unsigned int size; void Resize(unsigned int newSize); };
struct SourceArray { int pad0[13]; unsigned int* data; unsigned int size; };
class FUN_009B6870_Class { public: int pad0[13]; GArrayDataBase array; void CopyFrom(const SourceArray& source); };
// Copies the source array into this array after resizing it.
// FUNCTION: 0x009B6870
void FUN_009B6870_Class::CopyFrom(const SourceArray& source) {
    FUN_009B6870_Class* self = this;
    GArrayDataBase* destination = &self->array;
    destination->Resize(source.size);
    unsigned int count = self->array.size;
    for (unsigned int i = 0; i < count; ++i)
        destination->data[i] = source.data[i];
}
