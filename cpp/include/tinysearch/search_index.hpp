#pragma once
#include <algorithm>
#include <cctype>
#include <map>
#include <set>
#include <string>
#include <vector>
namespace tinysearch {
class SearchIndex {
 public:
  bool add(const std::string& id,const std::string& text) {
    if(id.empty() || id.size()>64 || text.size()>65536) return false;
    std::set<std::string> terms=tokenize(text);
    documents_[id]=terms; return true;
  }
  bool erase(const std::string& id) { return documents_.erase(id)!=0; }
  std::vector<std::string> search(const std::string& query,bool require_all=false) const {
    std::set<std::string> q=tokenize(query); std::vector<std::pair<int,std::string> > scored;
    if(q.empty()) return std::vector<std::string>();
    for(std::map<std::string,std::set<std::string> >::const_iterator d=documents_.begin();d!=documents_.end();++d) {
      int hits=0; for(std::set<std::string>::const_iterator t=q.begin();t!=q.end();++t) if(d->second.count(*t)) ++hits;
      if((require_all && hits==static_cast<int>(q.size())) || (!require_all && hits>0)) scored.push_back(std::make_pair(hits,d->first));
    }
    std::sort(scored.begin(),scored.end(),[](const std::pair<int,std::string>& a,const std::pair<int,std::string>& b){return a.first!=b.first?a.first>b.first:a.second<b.second;});
    std::vector<std::string> out; for(std::size_t i=0;i<scored.size();++i) out.push_back(scored[i].second); return out;
  }
  std::size_t size() const { return documents_.size(); }
 private:
  static std::set<std::string> tokenize(const std::string& s) {
    std::set<std::string> out; std::string word;
    for(std::size_t i=0;i<s.size();++i) { unsigned char c=static_cast<unsigned char>(s[i]); if(std::isalnum(c)) word+=static_cast<char>(std::tolower(c)); else if(!word.empty()){out.insert(word);word.clear();} }
    if(!word.empty()) out.insert(word); return out;
  }
  std::map<std::string,std::set<std::string> > documents_;
};
}
