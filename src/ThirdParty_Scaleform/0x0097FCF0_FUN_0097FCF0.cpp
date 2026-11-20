struct ScaleformStringNode { const char* data; int unk4[3]; unsigned flags; int length; };
struct ScaleformStringRef { ScaleformStringNode* node; int GetLengthCached(); void SetValid() { node->flags |= 0x08000000; } };
class GUTF8Util { public: static int __stdcall GetLength(const char* utf8, int bytes); };
// Returns the cached byte length, computing it and marking it valid when needed.
// FUNCTION: 0x0097FCF0
int ScaleformStringRef::GetLengthCached()
{
    int bytes = node->length;
    if ((node->flags & 0x08000000) != 0)
        return bytes;
    int length = GUTF8Util::GetLength(node->data, bytes);
    if (length != bytes)
        return length;
    SetValid();
    return length;
}
