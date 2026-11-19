namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    wchar_t buf[8];
    int pad[3];
};
}

class Renderer {
public:
    class FrameBufferFilter {
    public:
        void* GetTextureParameter(void* name);
        void* SetTextureParameter(void* name, void* texture_handle);
    };

    static bool __cdecl BindTargetToFilter(void* filter, void* target, wchar_t* param);
};

// FUNCTION: 0x0045D2F0
bool __cdecl Renderer::BindTargetToFilter(void* filter, void* target, wchar_t* param)
{
    if (filter && target && ((char*)target)[0x28] && param && *(int*)((char*)target + 4) == 0) {
        std::wstring s(param);
        FrameBufferFilter* f = (FrameBufferFilter*)filter;
        if (f->GetTextureParameter(&s) != 0) {
        } else {
            f->SetTextureParameter(&s, (char*)target + 0x58);
            return true;
        }
    }
    return false;
}
