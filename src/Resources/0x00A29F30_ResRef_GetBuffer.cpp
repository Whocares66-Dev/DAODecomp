class ResRef {
public:
    char pad0[0x21];
    char f[1];
    char* GetBuffer();
};
// FUNCTION: 0x00A29F30
char* ResRef::GetBuffer()
{
    return f;
}
