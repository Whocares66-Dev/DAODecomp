namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Console {
class TemplateConsoleFunc {
public:
    static ECBase::ECString s_result;
    static void* ExecuteNoArguments();
};
}

// FUNCTION: 0x00844BF0
void* Console::TemplateConsoleFunc::ExecuteNoArguments()
{
    s_result.Assign(L"");
    return &s_result;
}
