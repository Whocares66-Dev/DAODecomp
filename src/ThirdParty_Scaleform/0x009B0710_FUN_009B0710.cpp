struct Handle { unsigned unk0 : 31; unsigned flag : 1; int value; int pad[5]; unsigned char byte1c; };
int FUN_009AF390(int a, int b, int c);

template<class T> struct GArrayDataBase {
  int pad[48];
  Handle* FUN_009AF2A0(unsigned int a, int b);
  void Insert(unsigned int index, const T* value);
  Handle* FUN_009B0710(unsigned int index, int value, int third, int fourth);
};
// Allocates and initializes a record and inserts its pointer into the array.
// FUNCTION: 0x009B0710
template<class T> Handle* GArrayDataBase<T>::FUN_009B0710(unsigned int index, int value, int third, int fourth) {
    Handle* h = ((GArrayDataBase<T>*)((char*)this + 0xc0))->FUN_009AF2A0(FUN_009AF390(value, third, fourth), fourth);
    fourth = (int)h;
    if (!h) return h;
    if (h->flag ? true : false) h->byte1c = (unsigned char)value;
    else h->value = value;
    Insert(index, (const T*)&fourth);
    return h;
}
template struct GArrayDataBase<int>;




