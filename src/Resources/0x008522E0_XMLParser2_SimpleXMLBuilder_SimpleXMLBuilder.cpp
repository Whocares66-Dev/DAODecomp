// Candidate for 0x008522E0 XMLParser2::SimpleXMLBuilder::SimpleXMLBuilder.

namespace std {
template<class T> struct vector {
    vector(unsigned int count);
    ~vector();
    int pad[3];
};
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad[6];
};
}

namespace XMLParser2 {

class SimpleXMLBuilderHelper {
public:
    SimpleXMLBuilderHelper(void* name, void* fromResources);  // 0x00852080
    virtual ~SimpleXMLBuilderHelper();
    virtual bool Parse();
    int unk04;
    int unk08;
    int unk0C;
};

class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void Characters(const wchar_t* text, int count) = 0;
};

class XMLBuilderBase : public IBuilder {
public:
    XMLBuilderBase(void* parser);  // 0x00852480
    virtual void Characters(const wchar_t* text, int count);
    virtual void StartElement(void* name, void* attributes);
    virtual void vf14(int a);
    virtual void vf18(int a);
};

class SimpleXMLBuilder : public SimpleXMLBuilderHelper, public XMLBuilderBase {
public:
    SimpleXMLBuilder(void* arg1, void* arg2, void* arg3);  // 0x008522E0
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    int pad14;
    std::wstring text;      // +0x18
    int pad30;
    std::vector<std::wstring> stack;  // +0x34
};

}  // namespace XMLParser2

// FUNCTION: 0x008522E0
XMLParser2::SimpleXMLBuilder::SimpleXMLBuilder(void* arg1, void* arg2, void* arg3)
    : SimpleXMLBuilderHelper(arg1, arg2), XMLBuilderBase((void*)unk0C),
      text(*static_cast<std::wstring*>(arg1)), stack(0) {
}
