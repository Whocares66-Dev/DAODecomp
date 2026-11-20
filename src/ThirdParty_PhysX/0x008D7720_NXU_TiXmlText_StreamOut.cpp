namespace NXU {
class TiXmlString { public: TiXmlString& append(const char* str, unsigned len); };
class TiXmlBase { public: static void PutString(char** str, TiXmlString* out); };
class TiXmlNode : public TiXmlBase { public: char pad0[0x20]; char* value; };
class TiXmlText : public TiXmlNode { public: char pad1[8]; bool cdata; void StreamOut(TiXmlString* out); };
}
// FUNCTION: 0x008D7720
void NXU::TiXmlText::StreamOut(NXU::TiXmlString* out)
{
    if (cdata) {
        out->append("<![CDATA[", 9);
        out->append(value + 8, *(unsigned*)value);
        out->append("]]>", 3);
    } else {
        TiXmlBase::PutString(&value, out);
    }
}

