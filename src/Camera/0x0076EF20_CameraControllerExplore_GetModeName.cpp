namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CameraControllerExplore {
public:
    std::wstring GetModeName();
};

// FUNCTION: 0x0076EF20
std::wstring CameraControllerExplore::GetModeName()
{
    return std::wstring(L"Exploration Mode");
}
