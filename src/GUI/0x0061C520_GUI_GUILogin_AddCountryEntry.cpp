namespace std {
class wstring {
public:
 int unk0; char buf[16]; unsigned size; unsigned capacity;
 wstring(); wstring(const char*); ~wstring();
 void resize(int);
 unsigned short* data() { unsigned short* p = *(unsigned short**)buf; if (capacity < 8) p = (unsigned short*)buf; return p; }
};
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* end;
 void push_back(const T&);
 int size() { if (!first) return 0; return last-first; }
};
}
class GUIISOEntry { public: int pad[0xa8/4]; GUIISOEntry(void*,void*); };
namespace GUTF8Util { int __stdcall GetLength(const char*,int); void __stdcall DecodeString(unsigned short*,const char*,int); }
class CountryListHandle {
public:
 virtual void unk0(); virtual void unk1(); virtual void unk2(); virtual void unk3(); virtual void unk4(); virtual void unk5(); virtual void unk6(); virtual void unk7(); virtual void unk8(); virtual void unk9();
 std::vector<void*>* GetAddress_0xC();
};
__forceinline void AddEntry(CountryListHandle& c, GUIISOEntry* p) { void* v = p; std::vector<void*>* list = c.GetAddress_0xC(); list->push_back(v); }
namespace GUI {
class AccountChoice {
public:
 virtual void unk0(); virtual void unk1(); virtual void unk2(); virtual void unk3(); virtual void unk4(); virtual void unk5(); virtual void unk6(); virtual void unk7(); virtual void unk8(); virtual void unk9(); virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13(); virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17(); virtual void unk18(); virtual void unk19(); virtual void unk20(); virtual void Set(int);
};
class GUILogin {
public:
 int pad0[0x1e0/4]; AccountChoice choice1e0; int pad1[(0x2a8-0x1e4)/4]; CountryListHandle countryList;
 void AddCountryEntry(const char*,const char*,bool);
};
}
// FUNCTION: 0x0061C520
void GUI::GUILogin::AddCountryEntry(const char* code, const char* name, bool select) {
 std::wstring wideName;
 std::wstring wideCode(code);
 wideName.resize(GUTF8Util::GetLength(name,-1));
 GUTF8Util::DecodeString(wideName.data(),name,-1);
 GUIISOEntry* entry = new GUIISOEntry(&wideCode,&wideName);
 AddEntry(countryList, entry);
 countryList.unk9();
 if (select == true) choice1e0.Set(countryList.GetAddress_0xC()->size()-1);
}





