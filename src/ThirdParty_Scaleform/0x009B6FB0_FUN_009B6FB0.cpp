class GArrayDataBase {
public:
    int* data;
    void Resize(unsigned int newSize);
};
struct ArrayOwner {
    int pad[13];
    GArrayDataBase array;
    int count;
};
// FUNCTION: 0x009B6FB0
void __fastcall FUN_009B6FB0(ArrayOwner* self)
{
    unsigned int newSize = self->count + 1;
    self->array.Resize(newSize);
    self->array.data[newSize - 1] = 0;
}