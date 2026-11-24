#include <windows.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    int pad0[7];
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
    int GetFlag(unsigned int index);
    std::wstring* GetString(unsigned int index);
    void SetInteger(unsigned int index, int value);
    void SetFloat(unsigned int index, float value);
    void SetFlag(unsigned int index, int value);
    void SetString(unsigned int index, const std::wstring* value);
};

class CCObject {
public:
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int PlayAnimationStart(void* command, void* object);
};

__forceinline CDataArrays* CmdData(void* command)
{
    return *(CDataArrays**)((char*)command + 4);
}

// FUNCTION: 0x00744870
int Commands::PlayAnimationStart(void* command, void* object)
{
    if (object != 0) {
        CDataArrays* anim = new CDataArrays();
        anim->SetInteger(0, CmdData(command)->GetInteger(0));
        anim->SetInteger(2, CmdData(command)->GetInteger(2));
        anim->SetInteger(4, CmdData(command)->GetInteger(4));
        anim->SetInteger(5, CmdData(command)->GetInteger(5));
        anim->SetInteger(7, CmdData(command)->GetInteger(7));
        anim->SetFloat(3, CmdData(command)->GetFloat(3));
        anim->SetFlag(4, CmdData(command)->GetFlag(4));
        unsigned char noFlag = CmdData(command)->GetFlag(7) == 0;
        ((CCObject*)object)->AddSubAction(0x25, (int)anim, 0, noFlag, 0);
        int mode = CmdData(command)->GetInteger(1);
        std::wstring name(*CmdData(command)->GetString(0));
        if (name.size() != 0) {
            CDataArrays* second = new CDataArrays();
            second->SetString(0, &name);
            second->SetInteger(1, mode);
            if (mode == 0 || mode == 1) {
                ((CCObject*)object)->AddSubAction(5, (int)second, 1, 0, 0);
            } else if (mode == 2) {
                ((CCObject*)object)->AddSubAction(5, (int)second, 0, 0, 0);
            } else {
                delete second;
            }
        }
        return 1;
    }
    return 0;
}
