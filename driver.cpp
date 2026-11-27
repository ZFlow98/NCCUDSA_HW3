#include "test_support.hpp"

void show(const ATree& t) {
    AA::checkLinks(t);
    int rotations=0;
    for(const auto& e:t.trace()) {
        std::cout<<"RESTRUCTURE "<<e.kind<<' '<<e.z<<' '<<e.y<<' '<<e.x<<'\n';
        rotations+=(e.kind=="LL"||e.kind=="RR")?1:2;
    }
    std::cout<<"RESTRUCTURES "<<t.trace().size()<<"\nROTATIONS "<<rotations<<'\n';
    std::cout<<"PREORDER "<<preorder(AA::root(t))<<'\n';
    std::cout<<"VALID "<<(t.validateAVL()?1:0)<<'\n';
}
int main() {
    ATree t;
    std::string line;
    while(std::getline(std::cin,line)) {
        std::istringstream in(line); std::string cmd; int k,v;
        if(!(in>>cmd)) continue;
        try {
            if(cmd=="INSERT" && in>>k>>v) { t.insert(k,v); show(t); }
            else if(cmd=="ERASE" && in>>k) { t.erase(k); show(t); }
            else if(cmd=="ERASE_ITER" && in>>k) { t.erase(t.find(k)); show(t); }
            else if(cmd=="FIND" && in>>k) {
                auto p=t.find(k);
                if(p==t.end()) std::cout<<"NOT_FOUND\n";
                else std::cout<<"FOUND "<<(*p).key()<<' '<<(*p).value()<<'\n';
            } else if(cmd=="PRINT") { AA::checkLinks(t); std::cout<<"PREORDER "<<preorder(AA::root(t))<<'\n'; }
            else if(cmd=="CHECK") { AA::checkLinks(t); std::cout<<"VALID "<<(t.validateAVL()?1:0)<<'\n'; }
            else if(cmd=="SIZE") std::cout<<"SIZE "<<t.size()<<'\n';
            else if(cmd=="QUIT") return 0;
            else std::cout<<"ERROR invalid command\n";
        } catch(const std::exception& e) { std::cout<<"ERROR "<<e.what()<<'\n'; }
    }
}
