namespace std { struct wstring { int vptr; int data; int pad[3]; unsigned size; unsigned capacity; int compare(unsigned pos, unsigned count, const wchar_t* other, unsigned otherCount) const; bool FUN_004C1240(const wstring* other); }; }
// FUNCTION: 0x004C1240
bool std::wstring::FUN_004C1240(const wstring* other) {
    unsigned length = size;
    const wchar_t* text;
    if (capacity >= 8) text = (const wchar_t*)data;
    else text = (const wchar_t*)((char*)this + 4);
    return other->compare(0, other->size, text, length) < 0;
}
