#include "StdAfx.h"
#include "RemasterStrings.h"
#include "DataFormat.h"
#include <unordered_map>

namespace NDb {
namespace {
const unsigned char tableData[]={
#include "RemasterStringsData.inc"
0};
std::wstring FromUtf8(const std::string& text) {
  std::wstring out;
  for(size_t i=0;i<text.size();) {
    unsigned char c=text[i];unsigned code=c;size_t extra=0;
    if(c>=0xF0){code=c&0x07;extra=3;}else if(c>=0xE0){code=c&0x0F;extra=2;}else if(c>=0xC0){code=c&0x1F;extra=1;}
    for(size_t k=1;k<=extra && i+k<text.size();++k)code=(code<<6)|(text[i+k]&0x3F);
    i+=extra+1;out+=wchar_t(code);
  }
  return out;
}
std::vector<SRemasterString> Parse() {
  std::vector<SRemasterString> result;
  std::string text(reinterpret_cast<const char*>(tableData));
  size_t start=text.find('\n')+1; // header: id key en ru
  while(start>0 && start<text.size()) {
    size_t end=text.find('\n',start);if(end==std::string::npos)end=text.size();
    std::string line=text.substr(start,end-start);start=end+1;
    if(!line.empty() && line.back()=='\r')line.pop_back();
    if(line.empty())continue;
    std::vector<std::string> fields;size_t from=0;
    for(size_t tab;(tab=line.find('\t',from))!=std::string::npos;from=tab+1)fields.push_back(line.substr(from,tab-from));
    fields.push_back(line.substr(from));
    if(fields.size()<3)continue;
    SRemasterString entry;entry.id=std::atoi(fields[0].c_str());entry.key=fields[1];
    entry.english=FromUtf8(fields[2]);entry.russian=fields.size()>3?FromUtf8(fields[3]):std::wstring();
    result.push_back(entry);
  }
  return result;
}
}
const std::vector<SRemasterString>& RemasterStrings() {
  static const std::vector<SRemasterString> strings=Parse();
  return strings;
}
bool RussianGameData() {
  // Russian editions have Cyrillic in this original interface string.
  if(CString* sample=GetString(4382))
    for(wchar_t c:sample->szStr) if(c>=0x400 && c<=0x4ff) return true;
  return false;
}
std::wstring RemasterString(const char* key) {
  static const std::unordered_map<std::string,const SRemasterString*> index=[] {
    std::unordered_map<std::string,const SRemasterString*> map;
    for(const auto& entry:RemasterStrings())map.emplace(entry.key,&entry);
    return map;
  }();
  auto found=index.find(key);
  if(found==index.end())return std::wstring(key,key+strlen(key));
  const SRemasterString& entry=*found->second;
  if(CString* overridden=GetString(entry.id))return overridden->szStr;
  return RussianGameData() && !entry.russian.empty()?entry.russian:entry.english;
}
}
