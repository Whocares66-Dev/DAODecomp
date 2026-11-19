namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class MaterialObjectRef {
public:
    void* FindSemantic(void* name);
};

namespace Renderer {
class FrameBufferFilter {
public:
    void* FindSemantic(wchar_t* name);
private:
    int unk0;
    bool enabled4;
    bool enabled5;
    char pad6[0x2e];
    MaterialObjectRef* material34;
};
}

// FUNCTION: 0x0045D230
void* Renderer::FrameBufferFilter::FindSemantic(wchar_t* name)
{
    bool e4 = this->enabled4;
    if (e4 && this->enabled5) {
        if (name != 0) {
            std::wstring s(name);
            return this->material34->FindSemantic(&s);
        }
        return ((SmartData::Attribute*)this->material34)->Get();
    }
    return 0;
}
