extern "C" void _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
 wstring(const char*); ~wstring();
 unsigned find(wchar_t, unsigned) const;
 wstring substr(unsigned, unsigned) const;
private: wchar_t* ptr; unsigned size, capacity; wchar_t buf[8];
};
template<class T> class vector {
public:
 vector(unsigned int); void _Tidy() throw(); ~vector() { _Tidy(); }
 T& front() { T* f=first; if (!(f<=last)) _invalid_parameter_noinfo(); if (!(f<last)) _invalid_parameter_noinfo(); return *f; }
 T* data() { return size()!=0 ? &front() : 0; }
 unsigned size() const { return first==0 ? 0 : last-first; }
 int pad0; T* first; T* last; T* end;
};
}
class String { public: long WideToLongSigned(); };
class GFxMovieView {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
 virtual void SetVariableArray(int, const char*, int, void*, int, int);
 int unk4; void (__thiscall **cb)(void*);
};
struct Ptr { GFxMovieView* p; GFxMovieView* operator->() const { return p; } ~Ptr() { if(p) ((void (__fastcall *)(void*,int))p->cb[1])(p,0); } };
class GuiMovie { public: static const char s_fscRetvalPath[]; Ptr GetMovieView(); };
namespace PartyTactics { bool __cdecl ListConditions(int, int, std::vector<unsigned>*, std::vector<unsigned>*); }
class GuiFSCommand { public: static void ListTacticConditions(GuiMovie*, const char*); };
// FUNCTION: 0x00714AF0
void GuiFSCommand::ListTacticConditions(GuiMovie* movie, const char* text)
{
 std::vector<unsigned> ids(0);
 std::vector<unsigned> objects(0);
 std::wstring str(text);
 unsigned pos = str.find(L' ',0);
 int first = ((String*)&str.substr(0,pos))->WideToLongSigned();
 int second = ((String*)&str.substr(pos+1,0xffffffff))->WideToLongSigned();
 PartyTactics::ListConditions(first,second,&ids,&objects);
 movie->GetMovieView()->SetVariableArray(0,GuiMovie::s_fscRetvalPath,0,ids.data(),ids.size(),1);
 movie->GetMovieView()->SetVariableArray(0,"_root.fsc_retval2",0,objects.data(),objects.size(),1);
}
