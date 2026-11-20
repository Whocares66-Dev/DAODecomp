#include <stdio.h>
#include <stddef.h>
class TiXmlString {
public:
 struct Rep { unsigned size, capacity; char str[1]; };
 static Rep nullrep_;
 Rep* rep_;
 TiXmlString() : rep_(&nullrep_) {}
 ~TiXmlString() { if (rep_ != &nullrep_) operator delete(rep_); }
 const char* c_str() const { return rep_->str; }
};
class TiXmlBase { public: static void EncodeString(const TiXmlString&, TiXmlString*); };
class TiXmlText : public TiXmlBase {
public:
 char pad0[0x20];
 TiXmlString value;
 char pad24[8];
 bool cdata;
 void Print(FILE*, int) const;
};
// Prints text as CDATA or as an encoded XML string.
// FUNCTION: 0x004B66B0
void TiXmlText::Print(FILE* cfile, int depth) const {
 if (cdata) {
  fprintf(cfile, "\n");
  for (int i = 0; i < depth; ++i) fprintf(cfile, "    ");
  fprintf(cfile, "<![CDATA[%s]]>\n", value.c_str());
 } else {
  TiXmlString buffer;
  EncodeString(value, &buffer);
  fprintf(cfile, "%s", buffer.c_str());
 }
}
