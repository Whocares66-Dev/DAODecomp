// Candidate for 0x00852280 XMLParser2::SimpleXMLBuilder::EndElement.

namespace std {
template<class T> struct vector {
    bool empty();
    T* back();
    void pop_back();
};
struct wstring {
    wstring();
    ~wstring();
};
}

namespace ECBase {
struct ECString {
    bool operator==(unsigned short* text);
};
}

namespace XMLParser2 {
class XMLBuilderBase {
public:
    void EndElement(void* name);
};

class SimpleXMLBuilder : public XMLBuilderBase {
public:
    void EndElement(unsigned short* name);
    int pad0[9];
    std::vector<std::wstring> stack;
};
}

// FUNCTION: 0x00852280
void XMLParser2::SimpleXMLBuilder::EndElement(unsigned short* name)
{
    XMLBuilderBase::EndElement(name);
    if (!stack.empty()) {
        if (reinterpret_cast<ECBase::ECString*>(stack.back())->operator==(name)) {
            stack.pop_back();
        }
    }
}
