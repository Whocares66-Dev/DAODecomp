extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>
namespace std {
    class string {
    public:
        int unk00;
        union {
            char buf04[16];
            char* ptr04;
        };
        unsigned size14;
        unsigned cap18;
        ~string() throw();
        const char* c_str() const { return cap18 >= 16 ? ptr04 : buf04; }
    };

    class wstring {
    public:
        int unk00;
        wchar_t buf04[8];
        unsigned size;
        unsigned cap;
        wstring();
        wstring(const wstring& other);
        ~wstring();
        std::string FUN_004C3AE0();
    };
}

class ScriptTransport {
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0A();
    virtual void slot0B();
    virtual void slot0C();
    virtual void slot0D();
    virtual void slot0E();
    virtual void slot0F();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17(void* data, int len);
};

class CVirtualMachine {
public:
    char pad0[0x1968];
    ScriptTransport* transport;
};

class ScriptDebugger {
public:
    int ProcessCommand(int* pos);
private:
    CVirtualMachine* owner;
    int unk04;
    void* buf08;
    int unk0C;
    void* buf10;
    int unk14;
    char pad18[0xc0 - 0x18];
    int curFrame;

    int ReadInt(int* pos, unsigned int* out);
    int ReadString(int* pos, std::wstring* out);
    void ToggleExpanded(std::wstring name);
    void SendFrameVariables(int frame);
    int SelectFrame(int frame, int mode);
    int ResumeExecution(unsigned int mode);
};

// FUNCTION: 0x00A40450
int ScriptDebugger::ProcessCommand(int* pos)
{
    int offset = *pos;
    if (((char*)buf08)[*pos] == 'D') {
        if (((char*)buf08)[*pos + 1] == '0' && ((char*)buf08)[*pos + 2] == 'X' && ((char*)buf08)[*pos + 3] == 'e') {
            *pos += 4;
            return 0;
        }
        if (((char*)buf08)[*pos + 1] == '2' && ((char*)buf08)[*pos + 2] == 'F') {
            *pos += 3;
            _ReadWriteBarrier();
            unsigned int frame;
            if (ReadInt(pos, &frame) == 1 && ((char*)buf08)[*pos] == 'e') {
                *pos = *pos + 1;
                _ReadWriteBarrier();
                SelectFrame((int)frame - 1, 0);
                goto done;
            }
        }
        offset = *pos;
        if (((char*)buf08)[offset + 1] == '3' && ((char*)buf08)[offset + 2] == 'F') {
            *pos = offset + 3;
            std::wstring s;
            if (ReadString(pos, &s) == 1 && ((char*)buf08)[*pos] == 'e') {
                *pos = *pos + 1;
                ToggleExpanded(s);
                SendFrameVariables(curFrame);
                int size = (int)s.size;
                if (size > 0) {
                    ((char*)buf10)[0] = 'G';
                    ((char*)buf10)[1] = '3';
                    ((char*)buf10)[2] = 'S';
                    ((char*)buf10)[3] = 's';
                    ((char*)buf10)[4] = (char)((unsigned int)size >> 24);
                    ((char*)buf10)[5] = (char)(size >> 16);
                    ((char*)buf10)[6] = (char)(size >> 8);
                    ((char*)buf10)[7] = (char)size;
                    memcpy((char*)buf10 + 8, s.FUN_004C3AE0().c_str(), size);
                    ((char*)buf10)[size + 8] = 'e';
                    this->unk14 = size + 9;
                    owner->transport->slot17(buf10, unk14);
                }
                goto done;
            }
        }
        offset = *pos;
        char* p = (char*)buf08 + offset;
        if (p[1] == '4') {
            char operation = p[2];
            if (operation == '1') {
                if (p[3] == 'e') {
                    goto success;
                }
            } else if (operation == '2') {
                if (p[3] == 'e') {
                    *pos = offset + 4;
                    return ResumeExecution(0);
                }
            } else if (operation == '3' && p[3] == 'e') {
                *pos = offset + 4;
                return ResumeExecution(1);
            }
        }
    }
    *pos = 0x1000;
done:
    return 1;
success:
    *pos = offset + 4;
    return 0;
}
