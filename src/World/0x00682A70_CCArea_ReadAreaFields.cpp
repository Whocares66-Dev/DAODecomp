#include "LocString.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "AIEventList.h"
#include "CCArea.h"
#include "SmartData/Attribute.h"
#include "Quaternion.h"
#include "ResRef.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>

// The game's external string entry points retain their call boundaries.
// Storage follows the verified ECString layout.
class AreaText {
    void FUN_004C0D90();
    void FUN_004C2480(const wchar_t*);
    void FUN_004C0DB0();
    AreaText& FUN_004C2AB0(const AreaText&);
    AreaText* FUN_004C36C0(const wchar_t*);
public:
    struct { int allocator; wchar_t buffer[8]; unsigned size, capacity; } storage;
    std::wstring& value() { return *reinterpret_cast<std::wstring*>(&storage); }
    __forceinline AreaText() { FUN_004C0D90(); }
    __forceinline AreaText(const wchar_t* s) { FUN_004C2480(s); }
    __forceinline ~AreaText() { FUN_004C0DB0(); }
    __forceinline AreaText& operator=(const AreaText& s) { return FUN_004C2AB0(s); }
    __forceinline AreaText* append(const wchar_t* s) { return FUN_004C36C0(s); }
    AreaText FUN_004C3BC0();
};

class EmptyAreaText : public AreaText {
public:
    explicit __forceinline EmptyAreaText(const wchar_t* s) : AreaText(s) {}
};
typedef char AreaText_size_matches_header[sizeof(AreaText) == sizeof(ECBase::ECString) ? 1 : -1];








template<> void std::vector<CCArea::StageEntry>::push_back(const CCArea::StageEntry&);

// FUNCTION: 0x00682A70
int CCArea::ReadAreaFields(unsigned* are_gff)
{
    int success;
    unsigned element;
    struct {
        unsigned handle;
        char label[16];
    } list;
    unk19C[0] = {vfptr}.ReadFieldINT(are_gff, "ID", &success, 0);
    unk19C[1] = {vfptr}.ReadFieldINT(are_gff, "Creator_ID", &success, 0);
    unk19C[2] = {vfptr}.ReadFieldDWORD(are_gff, "Version", &success, 0);
    unk138[4] = {vfptr}.ReadFieldCExoString(are_gff, "Comments", &success, EmptyAreaText(L""));

    if ({vfptr}.GetList(&list, are_gff, "Expansion_List") == 1) {
        int count = {vfptr}.GetListCount(&list);
        for (int i = 0; i < count; ++i) {
            {vfptr}.GetListElement(&element, &list, i);
            ExpansionEntry* expansion = new ExpansionEntry;
            if (!expansion)
                return 0;
            expansion->id = {vfptr}.ReadFieldINT(&element, "Expansion_ID", &success, 0);
            unk19C[32].PushBack(expansion);
        }
    }

    AreaText script;
    {vfptr}.ReadFieldCResRef(are_gff, "OnHeartbeat", &success, CResRef("")).ToString(&script);
    {vfptr}.ReadFieldCResRef(are_gff, "OnUserDefined", &success, CResRef("")).ToString(&script);
    {vfptr}.ReadFieldCResRef(are_gff, "OnEnter", &success, CResRef("")).ToString(&script);
    {vfptr}.ReadFieldCResRef(are_gff, "OnExit", &success, CResRef("")).ToString(&script);
    {vfptr}.ReadFieldCResRef(are_gff, "ScriptResRefID", &success, CResRef("")).ToString(&script);

    eventScriptName = script;
    unk138[32] = {vfptr}.ReadFieldCExoLocString(are_gff, "Name", &success, LocString());
    nameAttribute.Set(unk138[32].GetText());

    AreaText rawTag = {vfptr}.ReadFieldCExoString(are_gff, "Tag", &success, EmptyAreaText(L""));
    tag = rawTag.FUN_004C3BC0();

    objectIds = {vfptr}.ReadFieldDWORD(are_gff, "Flags", &success, 0);
    const unsigned previousNoRest = noRest;
    noRest = {vfptr}.ReadFieldBYTE(are_gff, "NoRest", &success, previousNoRest);
    unk238 = {vfptr}.ReadFieldWORD(are_gff, "LoadScreenID", &success, 0);

    if ({vfptr}.GetList(&list, are_gff, "StageList") == 1) {
        int count = {vfptr}.GetListCount(&list);
        for (int i = 0; i < count; ++i) {
            {vfptr}.GetListElement(&element, &list, i);
            StageEntry entry;
            entry.position.x = {vfptr}.ReadFieldFLOAT(&element, "XPosition", &success, 0);
            entry.position.y = {vfptr}.ReadFieldFLOAT(&element, "YPosition", &success, 0);
            entry.position.z = {vfptr}.ReadFieldFLOAT(&element, "ZPosition", &success, 0);

            Quaternion q(0, 0, 0, 1);
            q.x = {vfptr}.ReadFieldFLOAT(&element, "XOrientation", &success, 0);
            q.y = {vfptr}.ReadFieldFLOAT(&element, "YOrientation", &success, 0);
            q.z = {vfptr}.ReadFieldFLOAT(&element, "ZOrientation", &success, 0);
            q.w = {vfptr}.ReadFieldFLOAT(&element, "WOrientation", &success, 1);

            AxisVector3 out;
            const Vector3& direction = *q.GetYAxis(reinterpret_cast<Vector3*>(&out));
            entry.direction.x = direction.x;
            entry.direction.y = direction.y;
            entry.direction.z = direction.z;

            ResRef resource = {vfptr}.ReadFieldCResRef(&element, "TemplateResRef", &success, CResRef(""));
            resource.ToString(&entry.resource);
            entry.resource.append(L".stg");
            entry.tag = {vfptr}.ReadFieldCExoString(&element, "Tag", &success, EmptyAreaText(L""));
            stages.push_back(entry);
        }
    }

    northAttribute.Set({vfptr}.ReadFieldINT(are_gff, "North", &success, 0));
    reverbPreset = {vfptr}.ReadFieldCExoString(are_gff, "ReverbPreset", &success, EmptyAreaText(L""));
    musicPreset = {vfptr}.ReadFieldCExoString(are_gff, "MusicPreset", &success, EmptyAreaText(L""));

    return 1;
}

