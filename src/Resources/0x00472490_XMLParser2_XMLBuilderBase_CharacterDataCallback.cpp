// Candidate for 0x00472490 XMLParser2::XMLBuilderBase::CharacterDataCallback.

namespace XMLParser2 {
class XMLBuilderBase {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void EndElement(void* name);
    virtual void CharacterData(void* text, void* count);
    static void __cdecl CharacterDataCallback(void* userData, void* a, void* b);
};
}

// FUNCTION: 0x00472490
void __cdecl XMLParser2::XMLBuilderBase::CharacterDataCallback(void* userData, void* a, void* b)
{
    ((XMLParser2::XMLBuilderBase*)userData)->CharacterData(a, b);
}
