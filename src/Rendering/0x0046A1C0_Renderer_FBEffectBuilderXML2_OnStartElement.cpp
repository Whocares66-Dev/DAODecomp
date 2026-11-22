namespace std {
template<class T>
struct list {
    int pad[4];
    void push_back(const T& v);
};
}

namespace Renderer {
class FrameBufferEffect;
class FrameBufferResource;
class FrameBufferStage;
class FrameBufferFilter;
class FBEffectBuilderXML2 {
public:
    void OnStartElement(wchar_t* element, wchar_t** attrs);
    void PushState(int state);
    void ReadElementAttributes(wchar_t** attrs);
    void StartResourceElement(wchar_t* element, wchar_t** attrs);
    virtual ~FBEffectBuilderXML2();
    void* expat;
    int field8;
    int stateValue;
    std::list<int> items;
    void* outVec;
    int counter;
    FrameBufferEffect* effect;
    FrameBufferResource* resource;
    FrameBufferStage* stage;
    FrameBufferFilter* filter;

};
}

extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// FUNCTION: 0x0046A1C0
void Renderer::FBEffectBuilderXML2::OnStartElement(wchar_t* element, wchar_t** attrs) {
    if (stateValue == 10 || stateValue == 11) return;
    if (_wcsicmp(element, L"Effect") == 0) {
        if (stateValue == 0 && !effect) {
            PushState(1);
            ReadElementAttributes(attrs);
        } else {
            int errorState = 10;
            stateValue = errorState;
            items.push_back(errorState);
            ++counter;
            field8 = 2;
        }
    } else if (_wcsicmp(element, L"Resources") == 0) {
        if (stateValue == 1 && effect) {
            PushState(3);
        } else {
            PushState(10);
            field8 = 2;
        }
    } else if (_wcsicmp(element, L"implementation") == 0) {
        if (stateValue == 1) {
            PushState(5);
        } else {
            PushState(10);
            field8 = 2;
        }
    } else if (_wcsicmp(element, L"stage") == 0) {
        if (stateValue == 5 && !stage) {
            PushState(6);
            ReadElementAttributes(attrs);
        } else {
            PushState(10);
            field8 = 2;
        }
    } else if (_wcsicmp(element, L"filter") == 0) {
        if (stateValue == 6 && !filter) {
            PushState(7);
            ReadElementAttributes(attrs);
        } else {
            PushState(10);
            field8 = 2;
        }
    } else if (stateValue == 3) {
        if (!resource && effect) {
            PushState(4);
            StartResourceElement(element, attrs);
        } else {
            PushState(10);
            field8 = 2;
        }
    }
}
