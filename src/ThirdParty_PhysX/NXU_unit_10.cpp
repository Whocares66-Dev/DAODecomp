#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089DEA0_NXU_EnumToString.cpp
// FUNCTION: 0x0089DEA0 NXU::EnumToString
const char *NXU::EnumToString(NxShapeCompartmentType value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_COMPARTMENT_SW_RIGIDBODY";
    case 2:
        return "NX_COMPARTMENT_HW_RIGIDBODY";
    case 4:
        return "NX_COMPARTMENT_SW_FLUID";
    case 8:
        return "NX_COMPARTMENT_HW_FLUID";
    case 0x10:
        return "NX_COMPARTMENT_SW_CLOTH";
    case 0x20:
        return "NX_COMPARTMENT_HW_CLOTH";
    case 0x40:
        return "NX_COMPARTMENT_SW_SOFTBODY";
    case 0x80:
        result = "NX_COMPARTMENT_HW_SOFTBODY";
        break;
    }
    return result;
}

#include <../../../Tools/NxuStream2/NXU_tinyxml.h>

// From src/ThirdParty_PhysX/0x008D6610_NXU_TiXmlElement_Print.cpp
// FUNCTION: 0x008D6610
void NXU::TiXmlElement::Print(NXU_FILE *file, int depth) const
{
    for (int i = 0; i < depth; ++i)
        nxu_fprintf(file, "\t\t");
    nxu_fprintf(file, "<%s", value.c_str());
    for (const TiXmlAttribute *a = attributeSet.First(); a; a = a->Next())
    {
        nxu_fprintf(file, " ");
        a->Print(file, depth);
    }
    if (!firstChild)
        nxu_fprintf(file, " />");
    else if (firstChild == lastChild && firstChild->ToText())
    {
        nxu_fprintf(file, ">");
        firstChild->Print(file, depth + 1);
        nxu_fprintf(file, "</%s>", value.c_str());
    }
    else
    {
        nxu_fprintf(file, ">");
        for (TiXmlNode *node = firstChild; node; node = node->NextSibling())
        {
            if (!node->ToText())
                nxu_fprintf(file, "\n");
            node->Print(file, depth + 1);
        }
        nxu_fprintf(file, "\n");
        for (int i = 0; i < depth; ++i)
            nxu_fprintf(file, "\t\t");
        nxu_fprintf(file, "</%s>", value.c_str());
    }
}

// From src/ThirdParty_PhysX/0x008D6760_NXU_TiXmlElement_StreamOut.cpp
// FUNCTION: 0x008D6760
void NXU::TiXmlElement::StreamOut(TiXmlOutStream *out) const
{
    out->append("<", 1);
    out->append(value.c_str(), value.length());
    for (const TiXmlAttribute *attr = attributeSet.First(); attr; attr = attr->Next())
    {
        out->append(" ", 1);
        attr->StreamOut(out);
    }
    if (firstChild)
    {
        out->append(">", 1);
        for (const TiXmlNode *node = firstChild; node; node = node->NextSibling())
            node->StreamOut(out);
        out->append("</", 2);
        out->append(value.c_str(), value.length());
        out->append(">", 1);
    }
    else
        out->append(" />", 3);
}

// From src/ThirdParty_PhysX/0x008D68C0_NXU_TiXmlDocument_LoadFile.cpp
// FUNCTION: 0x008D68C0
bool NXU::TiXmlDocument::LoadFile(NXU_FILE *file, TiXmlEncoding enc)
{
    if (!file)
    {
        SetError(2, 0, 0, TIXML_ENCODING_UNKNOWN);
        return false;
    }
    Clear();
    location.row = location.col = -1;
    nxu_fseek(file, 0, 2);
    int length = nxu_ftell(file);
    nxu_fseek(file, 0, 0);
    if (length == 0)
    {
        SetError(13, 0, 0, TIXML_ENCODING_UNKNOWN);
        return false;
    }
    TiXmlString data;
    data.reserve(length);
    char *buf = (char *)::operator new(length + 1);
    buf[0] = 0;
    if (nxu_fread(buf, length, 1, file) != 1)
    {
        SetError(2, 0, 0, TIXML_ENCODING_UNKNOWN);
        return false;
    }
    const char *lastPos = buf;
    const char *p = buf;
    buf[length] = 0;
    while (*p)
    {
        if (*p == '\n')
        {
            data.append(lastPos, (unsigned)(p - lastPos + 1));
            p++;
            lastPos = p;
        }
        else if (*p == '\r')
        {
            if (p - lastPos > 0)
                data.append(lastPos, (unsigned)(p - lastPos));
            char nl = '\n';
            data.append(&nl, 1);
            if (p[1] == '\n')
            {
                p += 2;
                lastPos = p;
            }
            else
            {
                p++;
                lastPos = p;
            }
        }
        else
        {
            p++;
        }
    }
    if (p - lastPos)
        data.append(lastPos, (unsigned)(p - lastPos));
    ::operator delete(buf);
    Parse(data.c_str(), 0, enc);
    if (error)
        return false;
    return true;
}

// From src/ThirdParty_PhysX/0x008D6C40_NXU_TiXmlComment_StreamOut.cpp
// FUNCTION: 0x008D6C40
void NXU::TiXmlComment::StreamOut(NXU::TiXmlOutStream *out) const
{
    out->append("<!--", 4);
    out->append(value.c_str(), value.length());
    out->append("-->", 3);
}

// From src/ThirdParty_PhysX/0x008D6D90_FUN_008D6D90.cpp
// FUNCTION: 0x008D6D90
void NXU::TiXmlDeclaration::CopyTo(NXU::TiXmlDeclaration *target) const
{
    NXU::TiXmlNode::CopyTo(target);
    target->version.assign(version.data(), version.length());
    target->encoding.assign(encoding.data(), encoding.length());
    target->standalone.assign(standalone.data(), standalone.length());
}

// From src/ThirdParty_PhysX/0x008D6DE0_NXU_TiXmlUnknown_StreamOut.cpp
// FUNCTION: 0x008D6DE0
void NXU::TiXmlUnknown::StreamOut(NXU::TiXmlOutStream *out) const
{
    out->append("<", 1);
    out->append(value.c_str(), value.length());
    out->append(">", 1);
}

// From src/ThirdParty_PhysX/0x008D7720_NXU_TiXmlText_StreamOut.cpp
// FUNCTION: 0x008D7720
void NXU::TiXmlText::StreamOut(NXU::TiXmlOutStream *out) const
{
    if (cdata)
    {
        out->append("<![CDATA[", 9);
        out->append(value.c_str(), value.length());
        out->append("]]>", 3);
    }
    else
    {
        TiXmlBase::PutString(value, out);
    }
}

#include <../../../Tools/NxuStream2/NXU_Streaming.h>

// Both NXU write-buffer vftables use this implementation in slot 8.
// From src/ThirdParty_PhysX/0x008D86C0_FUN_008D86C0.cpp
// FUNCTION: 0x008D86C0
NxStream &NXU::MemoryWriteBuffer::storeWord(NxU16 value)
{
    storeBuffer(&value, sizeof(value));
    return *this;
}

#include <string.h>

// Appends bytes to the buffer, growing its allocation when necessary.
// From src/ThirdParty_PhysX/0x008D87B0_FUN_008D87B0.cpp
// FUNCTION: 0x008D87B0
NxStream &NXU::MemoryWriteBuffer::storeBuffer(const void *src, unsigned int size)
{
    if (currentSize + size > maxSize)
    {
        maxSize = currentSize + size + 0x1000;
        NxU8 *p = static_cast<NxU8 *>(::operator new(maxSize));
        if (data)
        {
            memcpy(p, data, currentSize);
            operator delete(data);
        }
        data = p;
    }
    memcpy(data + currentSize, src, size);
    currentSize += size;
    return *this;
}
