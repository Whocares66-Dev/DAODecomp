namespace std {
class wstring {
public:
 int raw[5]; unsigned length; int pad;
 wstring(const wchar_t* s);
 wstring(const wchar_t* s, unsigned n);
 ~wstring();
 wstring& append(const wstring& right);
};
}
namespace ECBase {
class ECString : public std::wstring {
 char marker[0];
public:
 ECString Trim(const wchar_t* chars);
};
}
extern wchar_t DAT_00AF029C[];
class XML_Document_Node {
public:
 int pad0[0x13]; std::wstring text;
 void AppendText(const wchar_t* src, unsigned int len);
};
// FUNCTION: 0x005B4F70
void XML_Document_Node::AppendText(const wchar_t* src, unsigned int len)
{
 ECBase::ECString b = ((ECBase::ECString&)std::wstring(src, len)).Trim(DAT_00AF029C);
 if (b.length > 0) {
  if (text.length != 0) {
   std::wstring sp(L" ");
   text.append(sp);
  }
  text.append(b);
 }
}

