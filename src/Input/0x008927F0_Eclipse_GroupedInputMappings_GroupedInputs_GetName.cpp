namespace std {
struct wstring {
    void* wstring_copy(void* source);
    ~wstring();
};
}

namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs {
public:
    int pad0[0x47];
    std::wstring name;
    void* GetName(void* out);
};
}
}

// FUNCTION: 0x008927F0
void* Eclipse::GroupedInputMappings::GroupedInputs::GetName(void* out)
{
    volatile int tmp = 0;
    static_cast<std::wstring*>(out)->wstring_copy(&this->name);
    return out;
}
