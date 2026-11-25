#include "Input.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Eclipse { class GroupedInputMappings { public: class GroupedInputs { public: void AddInputBindingEntries(int*,int*); }; GroupedInputs* GetAction(std::wstring); void AddInputMapping(const std::wstring&, int); }; }
// FUNCTION: 0x00894C40
void Eclipse::GroupedInputMappings::AddInputMapping(const std::wstring& name, int input) {
 int a = 0; int b;
 a = Input::Get()->AppendBinding(&a, (int*)input);
 b = 0; b = Input::Get()->AppendBinding(&b, (int*)input);
 GetAction(name)->AddInputBindingEntries(&a, &b);
}

