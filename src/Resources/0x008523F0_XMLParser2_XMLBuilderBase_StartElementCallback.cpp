namespace XMLParser2 {
class XMLBuilderBase {
public:
    virtual void vf0();
    virtual void vf4(void* name, void* attributes);
    virtual void EndElement(void* name);
    static void __cdecl StartElementCallback(void* userData, void* name, void* attributes);
};
}

// FUNCTION: 0x008523F0
void __cdecl XMLParser2::XMLBuilderBase::StartElementCallback(void* userData, void* name, void* attributes)
{
    ((XMLParser2::XMLBuilderBase*)userData)->vf4(name, attributes);
}
