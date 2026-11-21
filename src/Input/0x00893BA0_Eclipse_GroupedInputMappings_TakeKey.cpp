extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring {
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
    int hdr[3]; wchar_t buf[8];
};
template<class T> struct vector {
 int unk0; T* first; T* last; T* end;
 static T s_default;
 __forceinline unsigned size() const { return first ? (unsigned)(last-first) : 0; }
 __forceinline T& at(unsigned i) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& operator[](unsigned i) { if(size() > i) return at(i); return s_default; }
};
}
namespace Eclipse {
class GroupedInputMappings {
public:
 class GroupedInputs {
 public:
  int* GetKeyWord(int*, int);
  void SetKey(unsigned int*, int);
  std::wstring GetName();
 };
 class AttrStub { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); };
 char pad0[0x58]; AttrStub attr; char pad1[0x7c];
 std::vector<GroupedInputs*> actions;
 __forceinline GroupedInputs*& At(unsigned i) { return actions[i]; }
 std::wstring TakeKey(int* key);
};
}
// FUNCTION: 0x00893BA0
std::wstring Eclipse::GroupedInputMappings::TakeKey(int* key) {
 std::wstring result(L"");
 if (*key == 0) return result;
 {
  unsigned int i=0;
  while (true) {
   unsigned count = actions.size();
   if (i >= count) break;
   unsigned int slot=0; do {
    int local;
    if (*At(i)->GetKeyWord(&local,slot)==*key) {
     unsigned int v=0;
     At(i)->SetKey(&v,slot);
     result=At(i)->GetName();
    }
    ++slot;
   } while (slot <= 1);
   ++i;
  }
 }
 attr.vf24();
 return result;
}



