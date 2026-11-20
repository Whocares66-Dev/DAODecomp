struct Buffer {
    unsigned short* data;
    unsigned int count;
    void Trim();
};
// Removes a trailing null character from a counted wide-character buffer.
// FUNCTION: 0x009850B0
void Buffer::Trim()
{
    if (count <= 0 || data[count - 1] != 0)
        return;
    --count;
}
