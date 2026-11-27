#include <stdio.h>
#include "AddInsManager.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "TiXmlDocument.h"

inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_) {
        ::operator delete(rep_);
    }
}

inline TiXmlDocument::~TiXmlDocument()
{
}

// FUNCTION: 0x005F16C0
bool AddInsManager::CreateDefaultAddInsXml()
{
    bool ok = true;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"OPTIONS")) + L"AddIns.xml";
    TiXmlDocument doc(path.ToNarrow().c_str());
    doc.Parse("<?xml version=\"1.0\" encoding=\"utf-8\" ?>\n<!--   AddIn information -->\n<AddInsList>\n</AddInsList>", 0, 0);
    FILE* fp = _wfopen(path.c_str(), L"wb");
    if (!fp || !doc.SaveFile(fp)) {
        ECBase::ECString msg(L"SaveAddIns() : Failed to create new default AddIns.xml file.");
        ok = false;
    }
    if (fp) {
        fclose(fp);
    }
    return ok;
}
