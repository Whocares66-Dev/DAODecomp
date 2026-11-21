namespace std { struct wstring { wstring(const wstring&); ~wstring(); int pad[7]; }; }
class Input { public: static Input* Get(); int AppendBinding(int*, int); };
namespace Eclipse { class GroupedInputMappings { public: class GroupedInputs { public: void AddInputBindingEntries(int*,int*); }; GroupedInputs* GetAction(std::wstring); void AddInputMapping(const std::wstring&, int); }; }
// FUNCTION: 0x00894C40
void Eclipse::GroupedInputMappings::AddInputMapping(const std::wstring& name, int input) {
 int a = 0; int b;
 a = Input::Get()->AppendBinding(&a, input);
 b = 0; b = Input::Get()->AppendBinding(&b, input);
 GetAction(name)->AddInputBindingEntries(&a, &b);
}

