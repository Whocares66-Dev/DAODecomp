namespace std {
class wstring {
public:
    int unk00;
    wchar_t buf[8];
    unsigned size;
    unsigned capacity;
    wstring();
    ~wstring();
    const wchar_t* c_str() const { return 8 <= capacity ? *(wchar_t* const*)buf : buf; }
};
}
namespace ECBase { class ECString { public: static void __cdecl Format(void* dest, unsigned short* format, ...); }; }
class ScriptDebugger {
public:
    std::wstring FormatVariable(int slot, const std::wstring& name, void* type);
    std::wstring FormatValue(int slot, void* type);
    std::wstring GetTypeName(void* type);
};
// FUNCTION: 0x00A3E790
std::wstring ScriptDebugger::FormatVariable(int slot, const std::wstring& name, void* type)
{
    std::wstring result;
    ECBase::ECString::Format(&result, (unsigned short*)L"%s %s = %s", GetTypeName(type).c_str(), name.c_str(), FormatValue(slot, type).c_str());
    return result;
}

