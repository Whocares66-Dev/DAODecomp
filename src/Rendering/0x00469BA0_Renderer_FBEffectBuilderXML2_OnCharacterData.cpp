#include <string.h>
namespace std { template<class T> struct list { int pad[5]; void push_back(const T& value); }; }
class Renderer {
public:
    bool StripHashComment(wchar_t* text);
    static bool __cdecl FBParseFilterLine(void* effect, void* filter, wchar_t* line);
    class FBEffectBuilderXML2;
};
class Renderer::FBEffectBuilderXML2 : public Renderer {
public:
    int pad0[2];
    int field8;
    int stateValue;
    std::list<int> items;
    int counter;
    void* field28;
    int unk2C;
    int unk30;
    void* field34;
    void PushState(int state);
    void OnCharacterData(wchar_t* text, int length);
};
// FUNCTION: 0x00469BA0
void Renderer::FBEffectBuilderXML2::OnCharacterData(wchar_t* text, int length) {
    static wchar_t s_text[512];
    if (stateValue != 10 && stateValue != 11 && stateValue == 7) {
        int i = 0;
        if (field28 == 0 || field34 == 0) {
            length = 10;
            stateValue = 10;
            items.push_back(length);
            counter = counter + 1;
            field8 = 1;
            return;
        }
        i = 0;
        do {
            wchar_t c = text[i];
            if (c != 9 && c != 10 && c != 0x20) {
                int count = (length - i) * 2;
                if (count >= 0x200) count = 0x1fe;
                memcpy(s_text, text + i, count);
                s_text[count / 2] = 0;
                if (StripHashComment(s_text) != true) return;
                if (FBParseFilterLine(field28, field34, s_text)) return;
                PushState(10);
                field8 = 5;
                return;
            }
            i = i + 1;
        } while (i < length);
    }
}
