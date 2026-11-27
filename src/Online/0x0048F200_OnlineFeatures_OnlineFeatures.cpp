#include "OnlineFeatures.h"
#include "LockerManager.h"

extern unsigned char DAT_00C23980;

// FUNCTION: 0x0048F200
OnlineFeatures::OnlineFeatures()
    : unk60(0)
    , unk61(0)
    , unk62(0)
    , attr64(false)
    , attr74(false)
    , attr84(false)
    , attr94(false)
    , attrA4(ECBase::ECString())
    , attrCC(false)
    , unkDC(0)
    , unkDD(0)
    , unkDE(0)
    , unkE3(0)
    , unkE6(0)
    , unkE8(0)
    , unkEC(0)
    , unkED(0)
    , textTable(ECBase::ECString())
    , vec11C(0)
    , vec12C(0)
    , unk13C(0)
    , vec6B80(0)
    , unk6B90(0)
    , vec6C90(0)
    , vec6CE8(0)
    , vec6CF8(0)
    , httpManager(0)
    , p6EE8(0)
    , unk6EEC(0)
    , vec6EF0(0)
    , vec6F00(0)
{
    unkE0 = 1;
    unkE1 = 1;
    unkE2 = 1;
    unk6D08 = 1;
    p6D0C = 0;
    p6D10 = 0;
    p6D14 = 0;
    lockerManager = new LockerManager();
    offerMgr = 0;
    contentManager = 0;
    contentManager2 = 0;
    attr64.Set(false);
    attr74.Set(false);
    attr84.Set(false);
    attr94.Set(false);
    attrCC.Set(false);
    unkE4 = 0;
    unkE5 = 0;
    DAT_00C23980 = 0;
    file6F10 = 0;
    textTable.entries[0].Assign(L"https://biostore.bioware.com/dao_prc/1.0");
    textTable.entries[1] = ECBase::ECString(1L, 0);
    textTable.entries[2].Assign(L"https://biostore.bioware.com/dao_prc/1.0/balance.php");
    textTable.entries[3].Assign(L"https://biostore.bioware.com/dao_prc/1.0/purchase.php");
    textTable.entries[4].Assign(L"https://biostore.bioware.com/dao_prc/1.0/getEntitlements.php");
    textTable.entries[5].Assign(L"https://biostore.bioware.com/dao_prc/1.0/cms_activation.php");
    textTable.entries[6].Assign(L"https://biostore.bioware.com/dao_prc/1.0/offers.php");
    textTable.entries[7].Assign(L"https://biostore.bioware.com/dao_prc/1.0/newsletter.php");
    textTable.entries[8].Assign(L"http://biostore.bioware.com/serverStatus.php");
    str6C74.Assign(L"");
}
