#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"
#include "XML_Document_Node.h"
#include "Gff4/Template.h"

extern ECBase::ECString g_emptyString;

namespace std {
// out of line in the exe (std::vector<?>::back 0x00599DB0, std::vector<unsigned int>::push_back 0x0086CC10)
template<> unsigned int& vector<unsigned int>::back();
template<> void vector<unsigned int>::push_back(const unsigned int& _Val);
}

// the vector's own push_back, emitted out of line (folded in the exe with std::vector<unsigned int>::push_back 0x0049D170)
template<> inline __declspec(noinline) void std::vector<GraphicsStructures::StreamData*>::push_back(GraphicsStructures::StreamData* const& _Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

__forceinline void Add(Gff4::Template& t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}

__forceinline ECBase::ECString& GetAttr(XML_Document_Node* n, const ECBase::ECString& name, const ECBase::ECString& def)
{
    return n->GetAttribute(name, const_cast<ECBase::ECString&>(def));
}

// FUNCTION: 0x0057A550
GraphicsStructures::XMLToGff4Converter::~XMLToGff4Converter()
{
}

// FUNCTION: 0x00599E80
int GraphicsStructures::XMLToGff4Converter::GetCurrentNodeType()
{
    return nodeStack.back();
}

// FUNCTION: 0x00599F00
void GraphicsStructures::XMLToGff4Converter::PopNodeType()
{
    nodeStack.pop_back();
}

// FUNCTION: 0x0059D380
void GraphicsStructures::XMLToGff4Converter::PushNodeType(const ECBase::ECString& name)
{
    unsigned int type = ParseNodeType(name);
    nodeStack.push_back(type);
}

// FUNCTION: 0x0059DD60
void GraphicsStructures::XMLToGff4Converter::ReadXMLData(void* node, void* out)
{
    StreamData* stream = ReadXMLStreamData(node);
    if (stream != 0) {
        PopNodeType();
        if (GetCurrentNodeType() == 10) {
            StoreSpawnVolumeData(stream, out);
            delete stream;
        } else {
            v0a8.push_back(stream);
        }
        PushNodeType(ECBase::ECString(L"Data"));
    }
}

// FUNCTION: 0x005A7900
void GraphicsStructures::XMLToGff4Converter::DefineMMHTemplates(void* xmlNode, Gff4::FlatFile* flatFile)
{
    {
        Gff4::Template t(0x61746164); // 'data'
        t.AddField(0x1817, 4);
        t.AddField(0x1818, 0);
        t.AddField(0x1819, 4);
        t.AddField(0x181b, 0);
        t.AddField(0x181c, 0);
        t.AddField(0x181d, 4);
        t.AddField(0x181e, 4);
        t.AddField(0x181f, 4);
        Add(t, 0x10, 0x8000000a);
        Add(t, 8, 0x80000002);
        tmplData = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c727477); // 'wtrl'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1894, 8);
        t.AddField(0x1895, 8);
        t.AddField(0x18c4, 0);
        Add(t, 6999, 0xa000ffff);
        tmplWeaponTrail = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x786f6262); // 'bbox'
        t.AddField(0x17a6, 0xc);
        t.AddField(0x17a7, 0xc);
        tmplBoundingBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73646e62); // 'bnds'
        Add(t, 0x1f51, 0xc);
        Add(t, 0x1f52, 0xc);
        Add(t, 0x1f53, 0xc);
        tmplBounds = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74727078); // 'xprt'
        t.AddField(0x185e, 4);
        t.AddField(0x17a4, 0xe);
        t.AddField(0x17a5, 4);
        t.AddField(0x1882, 4);
        tmplExport = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72747461); // 'attr'
        t.AddField(0x17a1, 0xe);
        t.AddField(0x17a2, 0xe);
        tmplAttribute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x61746f72); // 'rota'
        t.AddField(0x17a0, 0xd);
        tmplRotation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c737274); // 'trsl'
        t.AddField(0x179f, 0xc);
        tmplTranslation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c616373); // 'scal'
        t.AddField(0x1886, 8);
        tmplScale = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20747461); // 'att '
        t.AddField(0x1851, 4);
        t.AddField(0x1853, 0);
        t.AddField(0x1854, 0);
        t.AddField(0x1855, 0xe);
        t.AddField(0x1856, 4);
        t.AddField(0x1857, 10);
        tmplClothAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c746163); // 'catl'
        Add(t, 6999, 0xa000ffff);
        tmplClothAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c647476); // 'vtdl'
        t.AddField(0x1f5a, 5);
        t.AddField(0x1f5b, 5);
        t.AddField(0x1f5c, 4);
        t.AddField(0x1f5d, 4);
        t.AddField(0x1f5e, 4);
        t.AddField(0x1f5f, 4);
        tmplVertexDecl = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7267736d); // 'msgr'
        t.AddField(6000, 0xe);
        t.AddField(8000, 4);
        t.AddField(0x1f41, 4);
        t.AddField(0x1f42, 4);
        t.AddField(0x1f43, 4);
        t.AddField(0x1f44, 4);
        Add(t, 0x1f56, 0x80000000);
        Add(t, 0x1f57, 0x80000000);
        Add(t, 0x1f54, (unsigned int)tmplBounds | 0x40000000);
        Add(t, 0x1f59, (unsigned int)tmplVertexDecl | 0xc0000000);
        tmplMeshGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c636e); // 'nclt'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x1820, 0);
        t.AddField(0x1833, 8);
        t.AddField(0x1834, 8);
        t.AddField(0x1835, 8);
        t.AddField(0x1836, 8);
        t.AddField(0x1837, 8);
        t.AddField(0x1838, 8);
        t.AddField(0x1839, 8);
        t.AddField(0x183a, 8);
        t.AddField(0x183b, 8);
        t.AddField(0x183c, 8);
        t.AddField(0x183d, 8);
        t.AddField(0x183e, 4);
        t.AddField(0x183f, 10);
        t.AddField(0x1840, 8);
        t.AddField(0x1841, 8);
        t.AddField(0x1843, 0);
        t.AddField(0x1844, 0);
        t.AddField(0x1845, 0);
        t.AddField(0x1846, 0);
        t.AddField(0x1847, 0);
        t.AddField(0x1848, 0);
        t.AddField(0x1849, 0);
        t.AddField(0x184a, 0);
        t.AddField(0x184b, 0);
        t.AddField(0x184c, 0);
        t.AddField(0x184d, 0);
        t.AddField(0x184e, 0);
        t.AddField(0x184f, 0);
        t.AddField(0x1850, 0);
        t.AddField(0x17af, 0);
        t.AddField(0x17b0, 0);
        t.AddField(0x17b1, 0);
        t.AddField(0x17b2, 0);
        t.AddField(0x17b3, 0);
        t.AddField(0x17b4, 0);
        t.AddField(0x17b5, 0);
        t.AddField(0x1822, 0);
        t.AddField(0x1823, 0);
        t.AddField(0x17b6, 0);
        t.AddField(0x18a1, 0);
        t.AddField(0x1885, 0);
        t.AddField(0x1897, 0);
        Add(t, 0x1858, 0x80000000);
        Add(t, 0x1859, (unsigned int)tmplMeshGroup | 0x40000000);
        Add(t, 6999, 0xa000ffff);
        tmplCloth = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74737263); // 'crst'
        t.AddField(6000, 0xe);
        t.AddField(0x185b, 0);
        Add(t, 6999, 0xa000ffff);
        tmplCrust = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6e72746e); // 'ntrn'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        Add(t, 6999, 0xa000ffff);
        tmplTerrain = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74616d65); // 'emat'
        t.AddField(0x1866, 4);
        t.AddField(0x1867, 0xe);
        t.AddField(0x18c6, 0);
        t.AddField(0x18c7, 0);
        tmplEmitterAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73616d65); // 'emas'
        Add(t, 6999, 0xa000ffff);
        tmplEmitterAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x766e7073); // 'spnv'
        t.AddField(0x179d, 0);
        t.AddField(0x179e, 0);
        t.AddField(0x1893, 0);
        t.AddField(0x188d, 0);
        t.AddField(0x188e, 8);
        t.AddField(0x188f, 8);
        t.AddField(0x1890, 10);
        t.AddField(0x1891, 10);
        t.AddField(0x1892, 10);
        Add(t, 6999, 0xa000ffff);
        tmplSpawnVolume = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c656d61); // 'amel'
        t.AddField(0x1798, 8);
        t.AddField(0x1799, 8);
        t.AddField(0x179a, 8);
        t.AddField(0x179b, 0xf);
        tmplAgeMapElement = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616d61); // 'amap'
        t.AddField(0x1797, 4);
        Add(t, 6999, 0xa000ffff);
        tmplAgeMap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746d656e); // 'nemt'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x177b, 8);
        t.AddField(0x177c, 8);
        t.AddField(0x177d, 8);
        t.AddField(0x177e, 8);
        t.AddField(0x177f, 8);
        t.AddField(0x1780, 8);
        t.AddField(0x1781, 8);
        t.AddField(0x1782, 8);
        t.AddField(0x189b, 8);
        t.AddField(0x189c, 8);
        t.AddField(0x1783, 8);
        t.AddField(0x1784, 8);
        t.AddField(0x1785, 8);
        t.AddField(0x1786, 8);
        t.AddField(0x1787, 8);
        t.AddField(0x1788, 8);
        t.AddField(0x1789, 8);
        t.AddField(0x178a, 8);
        t.AddField(0x1828, 0xe);
        t.AddField(0x1829, 8);
        t.AddField(0x182a, 8);
        t.AddField(0x1795, 4);
        t.AddField(0x1796, 4);
        t.AddField(0x185a, 0);
        t.AddField(0x178c, 0);
        t.AddField(0x178e, 0);
        t.AddField(0x178f, 8);
        t.AddField(0x1790, 0);
        t.AddField(0x1791, 0);
        t.AddField(0x1792, 0);
        t.AddField(0x1793, 0);
        t.AddField(0x1794, 0);
        t.AddField(0x182b, 0);
        t.AddField(0x182c, 0);
        t.AddField(0x185f, 0);
        t.AddField(0x1863, 0);
        t.AddField(0x1887, 0xf);
        t.AddField(0x1888, 8);
        t.AddField(0x1889, 8);
        t.AddField(0x188c, 0xe);
        t.AddField(0x188a, 8);
        t.AddField(0x188b, 8);
        t.AddField(0x1896, 10);
        t.AddField(0x1899, 0);
        t.AddField(0x189a, 0);
        t.AddField(0x18a4, 4);
        t.AddField(0x18b1, 0);
        t.AddField(0x189e, 10);
        t.AddField(0x189f, 10);
        t.AddField(0x1824, 8);
        t.AddField(0x182d, 0);
        t.AddField(0x1825, 0);
        t.AddField(0x1826, 0);
        t.AddField(0x1827, 0);
        t.AddField(0x18a5, 0);
        t.AddField(0x18b5, 0xe);
        t.AddField(0x18b3, 0);
        t.AddField(0x18c4, 0);
        Add(t, 6999, 0xa000ffff);
        tmplEmitter = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x616c7073); // 'spla'
        t.AddField(0x18a6, 8);
        t.AddField(0x18a7, 8);
        t.AddField(0x18a8, 4);
        t.AddField(0x18a9, 4);
        t.AddField(0x18aa, 8);
        t.AddField(0x18ab, 8);
        t.AddField(0x18ac, 0);
        t.AddField(0x18ad, 8);
        t.AddField(0x18ae, 0);
        t.AddField(0x18af, 0);
        t.AddField(0x18b0, 0);
        t.AddField(0x18b4, 0xe);
        t.AddField(0x18c5, 0);
        t.AddField(0x18c8, 0xf);
        Add(t, 6999, 0xa000ffff);
        tmplSplat = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x676d656e); // 'nemg'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        Add(t, 6999, 0xa000ffff);
        tmplEmitterGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72706c6e); // 'nlpr'
        t.AddField(6000, 0xe);
        Add(t, 6999, 0xa000ffff);
        tmplLightProbe = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c66726e); // 'nrfl'
        t.AddField(0xc20, 0xe);
        tmplReflection = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7272696e); // 'nirr'
        t.AddField(0x186d, 0xe);
        t.AddField(0x18c0, 0x10);
        t.AddField(0x18c1, 0x10);
        t.AddField(0x18c2, 0x10);
        tmplIrradiance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c616e); // 'nalt'
        t.AddField(6000, 0xe);
        t.AddField(0x177a, 0xf);
        t.AddField(0x18c4, 0);
        Add(t, 6999, 0xa000ffff);
        tmplAmbientLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c706e); // 'nplt'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 5);
        t.AddField(0x1777, 0xf);
        t.AddField(0x1778, 8);
        t.AddField(0x1869, 8);
        t.AddField(0x186a, 8);
        t.AddField(0x186b, 8);
        t.AddField(0x1779, 0);
        t.AddField(0x1898, 0);
        t.AddField(0x18c3, 0);
        t.AddField(0x18c9, 0);
        t.AddField(0x18c4, 0);
        Add(t, 6999, 0xa000ffff);
        tmplPointLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70727375); // 'usrp'
        t.AddField(6000, 0xe);
        Add(t, 6999, 0xa000ffff);
        tmplUserProp = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616e73); // 'snap'
        t.AddField(6000, 0xe);
        Add(t, 6999, 0xa000ffff);
        tmplSnap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x67746d65); // 'emtg'
        t.AddField(6000, 0xe);
        Add(t, 6999, 0xa000ffff);
        tmplEmitterTarget = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e); // 'node'
        t.AddField(6000, 0xe);
        t.AddField(0x18ba, 0);
        t.AddField(0x186e, 5);
        Add(t, 6999, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d); // 'mshh'
        t.AddField(6000, 0xe);
        t.AddField(0x18a3, 0xe);
        t.AddField(0x1776, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x1820, 0);
        t.AddField(0x1821, 0);
        t.AddField(0x18a0, 0);
        t.AddField(0x189d, 0);
        t.AddField(0x1831, 0);
        t.AddField(0x1832, 0);
        t.AddField(0x18be, 0);
        t.AddField(0x18bf, 0xf);
        Add(t, 0x186f, 0x80000004);
        t.AddField(0x18c4, 0);
        Add(t, 6999, 0xa000ffff);
        t.AddField(0x18ca, 0);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }

    Gff4::Template root(0x686c646d); // 'mdlh'
    root.AddField(6000, 0xe);
    root.AddField(0x1775, 0xe);
    root.AddField(0x1868, 0xe);
    root.AddField(0x1870, 4);
    root.AddField(0x1883, 4);
    Add(root, 0x18a2, 0x8000000e);

    if (GetAttr(*(XML_Document_Node**)xmlNode, L"UseRemoteMaterial", L"0").WideToLong() != 0) {
        root.AddField(0x18bc, 0xc);
        root.AddField(0x18b7, 0xe);
        root.AddField(0x18b8, 8);
        root.AddField(0x18b9, 0);
        root.AddField(0x18bb, 8);
    }
    if (GetAttr(*(XML_Document_Node**)xmlNode, L"PreSimulateTime", g_emptyString).size() != 0) {
        root.AddField(0x18bd, 8);
    }
    Add(root, 6999, 0xa000ffff);
    flatFile->SetRootTemplate(&root);
}

// FUNCTION: 0x005AB820
bool GraphicsStructures::XMLToGff4Converter::BuildMMH(unsigned char** outData, int* outSize, unsigned int platform)
{
    if (root == 0) {
        return false;
    }
    DefineMMHTemplates(root, &f108);
    Gff4::FlatRef ref;
    f108.GetRootRef(&ref);
    ReadXMLModelNodes(root, &ref);
    f108.BuildImage(platform, outData, outSize);
    return true;
}

// FUNCTION: 0x005AB880
bool GraphicsStructures::XMLToGff4Converter::BuildPHY(unsigned char** outData, int* outSize, unsigned char* hasPhysics, unsigned int platform)
{
    *hasPhysics = 0;
    if (root == 0) {
        return false;
    }
    DefinePHYTemplates(&f1b4);
    Gff4::FlatRef ref;
    f1b4.GetRootRef(&ref);
    unsigned char r = ReadXMLPhysicsNodes(root, &ref);
    *hasPhysics = r;
    f1b4.BuildImage(platform, outData, outSize);
    return true;
}
