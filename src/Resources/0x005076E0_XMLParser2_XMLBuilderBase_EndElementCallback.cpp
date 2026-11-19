// Candidate for 0x005076E0 XMLParser2::XMLBuilderBase::EndElementCallback.

namespace XMLParser2 {
class XMLBuilderBase {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void EndElement(void* name);
    static void __cdecl EndElementCallback(void* userData, void* name);
};
}

// FUNCTION: 0x005076E0
void __cdecl XMLParser2::XMLBuilderBase::EndElementCallback(void* userData, void* name)
{
    ((XMLParser2::XMLBuilderBase*)userData)->EndElement(name);
}
