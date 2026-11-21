#include <wchar.h>
namespace std { template<class T> class list { public: void push_back(const T&); }; }
namespace Renderer {
class ISubmissionOperation { public: static unsigned int __cdecl Create(int kind, ...); };
class SubmissionStage { public: void AddOperation(unsigned int); };
class SQProgramBuilderXML2 { public: void ParseShadows(); void SelectStage(unsigned short*); char pad0[0x10]; SubmissionStage* stage; std::list<int> items; char pad1[0x40-0x14-sizeof(std::list<int>)]; int unk40; };
}
// FUNCTION: 0x00473730
void Renderer::SQProgramBuilderXML2::ParseShadows() {
 int v;
 wchar_t* tok = wcstok(0,L" \t");
 if (tok) {
  if (!_wcsicmp(tok,L"partitiongroup")) {
   tok = wcstok(0,L" \t");
   if (tok) {
    unsigned int op = ISubmissionOperation::Create(7,_wtoi(tok));
    unsigned int op2 = ISubmissionOperation::Create(8);
    SelectStage(0); stage->AddOperation(op); stage->AddOperation(op2); return;
   }
   v=3; items.push_back(v); unk40=3; return;
  }
  if (!_wcsicmp(tok,L"blurpartition")) {
   tok=wcstok(0,L" \t"); int val=0; if(tok) val=_wtoi(tok);
   unsigned int op=ISubmissionOperation::Create(9,val);
   SelectStage(0); stage->AddOperation(op); return;
  }
  if (!_wcsicmp(tok,L"bindbackbuffer")) {
   unsigned int op=ISubmissionOperation::Create(10);
   SelectStage(0); stage->AddOperation(op); return;
  }
  if (!_wcsicmp(tok,L"resetinvisiblecasters")) {
   unsigned int op=ISubmissionOperation::Create(11);
   SelectStage(0); stage->AddOperation(op); return;
  }
  v=3; items.push_back(v); unk40=3; return;
 }
 v=3; items.push_back(v); unk40=4;
}

