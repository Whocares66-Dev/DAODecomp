#pragma once


class AbilityGUIInfo;
class AbilityInstance;
class Alert;
class ArmyInfo;
class CCCreature;
class CCObject;
class CCWayPoint;
class CCreatureAttribute;
class ChanterEntry;
class ClassRank;
class CodexEntry;
class CodexGroup;
class ConversationLine;
class ConversationRecord;
class EffectGUIInfo;
class GUIISOEntry;
class HeroInfo;
class JournalEntry;
class MapLocation;
class MapTravelPoint;
class ModuleInfo;
class PRCDownloadingContent;
class PRCInstalledContent;
class PRCOffer;
class PartyMemberApproval;
class PartyPickerEntry;
class PartyTacticEntry;
class PlotGroup;
class PlotTip;
class Response;
class SaveFileInfo;
class Tutorial;

namespace GUI {
template<class T> class AppearanceSlider;
class AppearanceSliderGroup;
class ChampionshipScoreboardEntry;
class GUIScreenshotInfo;
class GeneralScoreboardEntry;
class HighlightInfo;
class Ingredient;
class Recipe;
class TournamentScoreboardEntry;

class GUICommunityFeatures { public: class tagFilterData; };
class GUIPaperdoll { public: class CharData; };
}

class ItemLocation {
public:
    void* GetItemAttributeByIndex(int index);
    int GetItemCount();
};
class FilteredGroupedItemView {
public:
    int GetEntryCount();
    void* GetEntry(int index);
};
class Equipment;
class Backpack;
class Inventory;
class ItemRepository;
class PlotItems;

namespace ECBase { template<class T> class ECDynArray; }

namespace SmartData {
// RTTI proves a single nonvirtual base at offset zero. Slots are inherited
// in destructor, advance, validity, key, value order.
class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl() {}
    virtual void IncrementDword_0x8() = 0;
    virtual int IsValid() = 0;
    virtual int GetKey() = 0;
    virtual void* GetValue() = 0;
};

template<class T> class PointerArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    virtual void IncrementDword_0x8() { ++index; }
    virtual int IsValid();
    virtual int GetKey() { return index; }
    virtual void* GetValue();
    union { T* view; ItemLocation* location; }; // +4
    int index;                                // +8
};
}
