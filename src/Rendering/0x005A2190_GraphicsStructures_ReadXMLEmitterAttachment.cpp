namespace std {
class wstring {
public:
    wstring(const wchar_t* text);
    ~wstring();

private:
    int pad[7];
};
}

class String : public std::wstring {
public:
    __forceinline String(const wchar_t* text) : std::wstring(text) {}
    int WideToLong();
};

namespace ECBase {
class ECString : public String {
public:
    __forceinline ECString(const wchar_t* text) : String(text) {}
};
}

extern ECBase::ECString g_emptyString;

class XML_Document_Node {
public:
    ECBase::ECString& GetAttribute(const ECBase::ECString& name, ECBase::ECString& defaultValue);
};

namespace Gff4 {
struct FieldInfo;

class TemplateView {
public:
    FieldInfo* FindFieldById(unsigned int fieldId);

private:
    int unk0[4];
};

class FlatRef {
public:
    TemplateView GetTemplateView();
    void* GetFieldPtr(FieldInfo* field);
    void SetDwordField(FieldInfo* field, const unsigned int* value);
    void SetByteField(FieldInfo* field, const unsigned char* value);
    void SetStringField(unsigned int fieldId, const ECBase::ECString& text);

    __forceinline void SetDwordField(unsigned int fieldId, unsigned int value)
    {
        SetDwordField(GetTemplateView().FindFieldById(fieldId), &value);
    }

    __forceinline void SetByteField(unsigned int fieldId, unsigned char value)
    {
        SetByteField(GetTemplateView().FindFieldById(fieldId), &value);
    }
};

void FlatRef::SetByteField(FieldInfo* field, const unsigned char* value)
{
    if (field)
        *static_cast<unsigned char*>(GetFieldPtr(field)) = *value;
}
}

class GraphicsStructures {
public:
    int ParseEmitterAttachmentType(const ECBase::ECString& name);
    void ReadXMLEmitterAttachment(XML_Document_Node* node, Gff4::FlatRef* out);
};

// FUNCTION: 0x005A2190
void GraphicsStructures::ReadXMLEmitterAttachment(XML_Document_Node* node, Gff4::FlatRef* out)
{
    out->SetDwordField(0x1866, ParseEmitterAttachmentType(node->GetAttribute(L"Type", g_emptyString)));
    out->SetStringField(0x1867, node->GetAttribute(L"Name", g_emptyString));
    out->SetByteField(0x18c6, node->GetAttribute(L"SpawnOnSurface", g_emptyString).WideToLong() != 0);
    out->SetByteField(0x18c7, node->GetAttribute(L"UseNormalForVelocity", g_emptyString).WideToLong() != 0);
}
