namespace DirtySDK {
unsigned char* TagFieldFind(unsigned char* record, unsigned char* nameArg);

// Removes a tag and its value from the record, trimming the whitespace left.
// FUNCTION: 0x00444780
int TagFieldDelete(unsigned char* record, unsigned char* name)
{
    unsigned char* data = TagFieldFind(record, name);
    if (!data)
        return -1;
    unsigned char* out = data;
    while (out != record && out[-1] > ' ')
        --out;

    unsigned char* scan = data;
    unsigned char* end = data;
    while (*scan >= ' ') {
        if (*scan == '=')
            break;
        if (*scan == ' ')
            end = scan;
        ++scan;
    }
    if (*scan != '=')
        end = scan;
    while (*end > 0 && *end <= ' ')
        ++end;
    while (*end)
        *out++ = *end++;
    while (out != record && out[-1] <= ' ')
        --out;
    *out = 0;
    return 0;
}
}
