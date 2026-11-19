// Candidate for 0x00852030 XMLParser2::SimpleXMLBuilderHelper::~SimpleXMLBuilderHelper.

class Resources {
public:
    void Release();
};

namespace ECMemory {
    void operator_delete(void* p);
}

namespace XMLParser2 {
class SimpleXMLBuilderHelper {
public:
    virtual ~SimpleXMLBuilderHelper();
    void* unk4;
    Resources unk8;
};
}

// FUNCTION: 0x00852030
XMLParser2::SimpleXMLBuilderHelper::~SimpleXMLBuilderHelper()
{
    void* p = unk4;
    if (p) {
        ECMemory::operator_delete(p);
        unk4 = 0;
    }
    unk8.Release();
}
