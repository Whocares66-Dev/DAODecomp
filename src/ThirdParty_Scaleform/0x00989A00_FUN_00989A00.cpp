struct Element { void Copy(int*); };
struct Buffer { int* data; int count; void Grow(int); void Insert(int*); };
// FUNCTION: 0x00989A00
void Buffer::Insert(int* value) { unsigned index = count + 1; Grow(index); ((Element*)(data + index * 9 - 9))->Copy(value); }
