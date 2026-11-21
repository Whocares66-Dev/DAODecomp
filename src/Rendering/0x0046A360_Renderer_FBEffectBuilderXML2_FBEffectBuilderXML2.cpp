namespace std {
template<class T>
struct list {
    int pad[4];

    ~list();
    void push_back(const T& value);
};
}

namespace Core {
template<class T>
struct ListQueue : std::list<T> {
    ListQueue(int n = 0);
};
}

class XMLParser2 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void* GetExpat();
};

namespace Renderer {
class FBEffectBuilderXML2 {
public:
    FBEffectBuilderXML2(void* parser, void* out);
    virtual ~FBEffectBuilderXML2();
    static void __cdecl CharacterDataHandler(void* userData, wchar_t* text, int length);
    static void __cdecl EndElementHandler(void* userData, wchar_t* name);
    static void __cdecl StartElementHandler(void* userData, wchar_t* name, wchar_t** attrs);
    void* expat;
    int unk8;
    int unkC;
    Core::ListQueue<void*> items;
    void* outVec;
    int counter;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
};
}

void* __cdecl XML_SetUserData(void* parser, void* userData);
void* __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
void* __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);
bool __cdecl XML_ParserReset(void* parser, void* encodingName);

// FUNCTION: 0x0046A360
Renderer::FBEffectBuilderXML2::FBEffectBuilderXML2(void* parser, void* out) {
    counter = 0;
    expat = ((XMLParser2*)parser)->GetExpat();
    outVec = out;
    unk8 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    parser = 0;
    unkC = 0;
    items.push_back(parser);
    counter = counter + 1;
    XML_ParserReset(expat, 0);
    XML_SetUserData(expat, this);
    XML_SetElementHandler(expat, StartElementHandler, EndElementHandler);
    XML_SetCharacterDataHandler(expat, CharacterDataHandler);
}
