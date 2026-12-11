#include "tinysearch/search_index.hpp"
#include <cassert>
int main(){ tinysearch::SearchIndex x; assert(!x.add("", "x")); assert(x.add("b","Python graphs")); assert(x.add("a","Python search search")); assert(x.size()==2); assert(x.search("python search")[0]=="a"); assert(x.search("python search",true).size()==1); assert(x.erase("a")); assert(x.search("search").empty()); assert(x.search("!!!").empty()); }
