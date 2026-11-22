namespace std {
class wstring { public: unsigned unk0; wchar_t buffer[8]; unsigned size; unsigned capacity; wstring(const wstring&); ~wstring(); wstring& operator=(const wstring&); wstring substr(unsigned, unsigned) const; wstring operator+(const wchar_t*) const; };
}
namespace ECBase { class ECString { public: bool EqualsNoCase(const wchar_t*); bool operator!=(ECString*); }; }
class Resource;
class Resources { public: Resource* resource; int Size(); void* Data(); ~Resources(); Resources& operator=(const Resources&); static Resources Find(void*, unsigned); };
extern int DAT_00AF046C;
class Stub { public: Stub* GetDword_0x0(); ECBase::ECString* GetAddress_0x1C(); void AssignWString_0x1C(const std::wstring*); };
namespace General { class SafePointer { public: void* target; unsigned char weak; SafePointer& Assign(void*); }; }
namespace Multithreading { template<class T> class SynchSafePointer : public General::SafePointer { public: SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer() { Release(); } void Release(); }; }
class XMLParserBase { public: virtual void dummy(); virtual void Parse(); };
namespace XMLParser2 { XMLParserBase* CreateXMLParser(void*, unsigned); void DestroyXMLParser(XMLParserBase*); }
namespace D3DDriver { class D3DGraphicsDriverManager { public: virtual ~D3DGraphicsDriverManager(); virtual void AcquireGraphicsDriver(); virtual void ReleaseDriver(); virtual bool Initialize(); virtual void Shutdown(); virtual void vf14(); virtual void DestroyDriver(); virtual void* GetCurrentDriver(); static D3DGraphicsDriverManager* Get(); }; }
namespace Graphics {
class MaterialObjectBuilderXML2 { public: virtual ~MaterialObjectBuilderXML2(); virtual void StartElement(const wchar_t*, const wchar_t**); virtual void EndElement(const wchar_t*); virtual void CharacterData(const wchar_t*, int); virtual void* TakeMaterialObject(); MaterialObjectBuilderXML2(XMLParserBase*, void*); char pad4[0xec]; };
class MaterialObjectManager { public: static Multithreading::SynchSafePointer<int> __stdcall Load(const std::wstring*); };
}
// FUNCTION: 0x004F72D0
Multithreading::SynchSafePointer<int> __stdcall Graphics::MaterialObjectManager::Load(const std::wstring* name)
{
    std::wstring a(*name);
    std::wstring b(*name);
    if (a.size > 3) {
        std::wstring sub = a.substr(a.size - 4, ~0u);
        if (!((ECBase::ECString*)&sub)->EqualsNoCase(L".mao")) {
            a = a + L".mao";
            b = a;
        }
    } else {
        a = a + L".mao";
        b = a;
    }
    a = a + L".xml";
    Resources res = Resources::Find(&a, DAT_00AF046C);
    if (!res.resource) {
        a = b;
        res = Resources::Find(&a, DAT_00AF046C);
    }
    std::wstring name2(*name);
    Multithreading::SynchSafePointer<int> obj(0);
    if (res.resource) {
        XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        MaterialObjectBuilderXML2* builder = new MaterialObjectBuilderXML2(
            parser, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        parser->Parse();
        obj.Assign(builder->TakeMaterialObject());
        delete builder;
        XMLParser2::DestroyXMLParser(parser);
    }
    if (!obj.target)
        return obj;
    if (*((Stub*)&obj)->GetDword_0x0()->GetAddress_0x1C() != (ECBase::ECString*)&name2)
        ((Stub*)&obj)->GetDword_0x0()->AssignWString_0x1C(&name2);
    return obj;
}
