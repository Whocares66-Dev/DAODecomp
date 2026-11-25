#include "CClientExoApp.h"
#include "GroupHostility.h"
#include "CCParty.h"
#include "CCCreature.h"

// The library's Commands: the CSCommandHandler's start / end handlers and their helpers (no header declares the class).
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
    int t = obj->typeId;
    if (t == 6) {
        if (userId == targetId) {
            if ((flags & 1) == 0) {
                return false;
            }
        } else {
            CCCreature* o2 = obj->GetCreature();
            int r = o2->GetHealth();
            if (r == 0) {
                if ((flags & 0x40) == 0) {
                    return false;
                }
            } else {
                int h = g_clientExoApp->groupHostility->ForScript_IsObjectHostile(targetId, userId);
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
                        h = g_clientExoApp->groupHostility->ForScript_IsObjectHostile(targetId, userId);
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
