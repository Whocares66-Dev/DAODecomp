class CCObject;
class CCParty;
class GroupHostility;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual CCObject* vf08();
    virtual void vf0c();
    virtual CCObject* vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1c();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6c();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7c();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8c();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9c();
    virtual void vfa0(); virtual void vfa4(); virtual void vfa8(); virtual void vfac();
    virtual void vfb0(); virtual void vfb4(); virtual void vfb8(); virtual void vfbc();
    virtual void vfc0(); virtual void vfc4(); virtual void vfc8(); virtual void vfcc();
    virtual void vfd0(); virtual void vfd4(); virtual void vfd8(); virtual void vfdc();
    virtual void vfe0(); virtual void vfe4(); virtual void vfe8(); virtual void vfec();
    virtual void vff0(); virtual void vff4(); virtual void vff8(); virtual void vffc();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10c();
    virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11c();
    virtual int vf120();
    char pad4[0x10];
    unsigned char type;   // +0x14
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class GroupHostility {
public:
    int ForScript_IsObjectHostile(int targetId, int userId);
};

class CClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* scriptBackend;   // +0x1b0
    CCObject* GetObjectById(unsigned int id);
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class Commands {
public:
    static bool IsValidAbilityTarget(int userId, int targetId, char flags);
};

// FUNCTION: 0x00742E00
bool Commands::IsValidAbilityTarget(int userId, int targetId, char flags)
{
    if ((flags & 0x20) != 0 && targetId == -1) {
        return true;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(targetId);
    if (obj == 0) {
        return false;
    }
    int t = obj->type;
    if (t == 6) {
        if (userId == targetId) {
            if ((flags & 1) == 0) {
                return false;
            }
        } else {
            CCObject* o2 = obj->vf10();
            int r = o2->vf120();
            if (r == 0) {
                if ((flags & 0x40) == 0) {
                    return false;
                }
            } else {
                int h = g_clientExoApp->scriptBackend->ForScript_IsObjectHostile(targetId, userId);
                if (h == 0) {
                    if ((flags & 2) == 0) {
                        return false;
                    }
                } else {
                    if (g_clientExoApp->GetParty()->IsInParty(userId) == 1
                        && g_clientExoApp->GetParty()->IsInParty(targetId) == 1) {
                        if (!(flags & 0x80)) {
                            return false;
                        }
                    } else {
                        h = g_clientExoApp->scriptBackend->ForScript_IsObjectHostile(targetId, userId);
                        if (h != 0 && (flags & 4) == 0) {
                            return false;
                        }
                    }
                }
            }
        }
    } else if (t == 10) {
        if ((flags & 8) == 0) {
            return false;
        }
    } else if (t == 12 && (flags & 0x10) == 0) {
        return false;
    }
    return true;
}
