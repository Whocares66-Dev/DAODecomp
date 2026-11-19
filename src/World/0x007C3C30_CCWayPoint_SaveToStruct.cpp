namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Gff4 {
class BlockRef {
public:
    void SetUInt8(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    void SetStringById(unsigned int id, void* value);
    bool HasField(unsigned int id);
    void SetTlkString(unsigned int fieldId, void* value);
};
}

class LocString {
public:
    void* GetText();
};

class MapNoteAttr {
public:
    LocString* GetAddress_0xC();
};

class CCObject {
public:
    char pad0[0x440];
    void SaveToStruct(void* structBuilder);
};

class CCWayPoint : public CCObject {
public:
    unsigned char hasMapNote;
    char pad1[3];
    unsigned char mapNoteEnabled;
    char pad2[3];
    int mapNoteType;
    MapNoteAttr mapNote;
    void SaveToStruct(void* saveStruct);
};

// FUNCTION: 0x007C3C30
void CCWayPoint::SaveToStruct(void* saveStruct)
{
    void* block = saveStruct;
    CCObject::SaveToStruct(saveStruct);
    *(unsigned char*)&saveStruct = hasMapNote;
    ((Gff4::BlockRef*)block)->SetUInt8(0x4146, &saveStruct);
    *(unsigned char*)&saveStruct = mapNoteEnabled;
    ((Gff4::BlockRef*)block)->SetUInt8(0x4147, &saveStruct);
    saveStruct = (void*)mapNoteType;
    ((Gff4::BlockRef*)block)->SetUInt32(0x4149, &saveStruct);
    if (((Gff4::BlockRef*)block)->HasField(0x414a)) {
        ((Gff4::BlockRef*)block)->SetTlkString(0x414a, mapNote.GetAddress_0xC());
        std::wstring s(L"");
        ((Gff4::BlockRef*)block)->SetStringById(0x4148, &s);
        return;
    }
    LocString* ls = mapNote.GetAddress_0xC();
    ((Gff4::BlockRef*)block)->SetStringById(0x4148, ls->GetText());
}
