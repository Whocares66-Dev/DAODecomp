struct BufferCursor {
    unsigned char* current;
    int unk4;
    unsigned char* end;
    void Grow();
};
struct Object936EF0 {
    int pad0[2];
    BufferCursor cursor;
    void Put(const unsigned char* value);
};
// FUNCTION: 0x00936EF0
void Object936EF0::Put(const unsigned char* value)
{
    cursor.current = (unsigned char*)((char*)cursor.current + 0x10);
    if (cursor.current >= cursor.end)
        cursor.Grow();
    if (cursor.current != 0)
        *cursor.current = *value;
}
