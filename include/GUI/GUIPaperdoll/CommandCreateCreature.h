#pragma once
#include <windows.h>
#include <new>
#include "ResourceHandle.h"
class CCCreature;
namespace SmartData {
class Attribute {
        public:
        virtual void s0();
        virtual void s1();
        virtual void s2();
        virtual void s3();
        virtual void s4();
        virtual void s5();
        virtual void s6();
        virtual void s7();
        virtual void s8();
        virtual void s9();
        virtual void s10();
        virtual void s11();
        virtual void s12();
        virtual void s13();
        virtual void s14();
        virtual void s15();
        virtual void s16();
        virtual void s17();
        virtual void s18();
        virtual void s19();
        virtual void s20();
        virtual void Set(void*);
        int Get();
    }
    ;
}

class CAppearance {
public:
    CAppearance();
    ~CAppearance();
    void CopyFrom(const void*);
    char p[0x50];
    unsigned char gender;
    char p1[7];
    unsigned short appearanceType;
    char p2[0x18a];
    ResourceHandle morphRef;
    char p3[4];
    unsigned GetModelKind(unsigned char);
};
namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x58/4];
    CCCreature* source;
    SmartData::Attribute paperCreature;
    static ResourceHandle s_pendingHeadMorph;
    class Command {
    public:
        Command() : unk04(false) {}
        virtual ~Command() {}
        virtual void Execute();
        virtual void Finish();
        bool unk04;
    };
    class CommandCreateCreature : public Command {
    public:
        CommandCreateCreature(int request, void* source, void* paperdoll, bool flagA, bool flagB);
        virtual ~CommandCreateCreature();
        virtual void Execute();
        virtual void Finish();
        int request;
        int pad0C;
        CAppearance appearance;
        CCCreature* unk200;
        CCCreature* source;
        GUIPaperdoll* paperdoll;
        bool flagA, flagB;
    };
    void RemovePaperCreature();
    void UpdateCamera(int);
    void UpdateCharGenScreenshot();
};
}
