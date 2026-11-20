namespace std {
struct wstring {
    void assign(const wchar_t* value, unsigned int count);
    void* FUN_004C4BE0(void* value);
};
}
void* FUN_004C4830(void* first, void* second);

// FUNCTION: 0x004C4BE0
void* std::wstring::FUN_004C4BE0(void* value)
{
    void* result = FUN_004C4830(value, this);
    int first = *(int*)result;
    int second = *(int*)(first + 4);
    if ((*(unsigned char*)((char*)result + second + 8) & 6) != 0)
        assign(L"", 0);
    return value;
}
