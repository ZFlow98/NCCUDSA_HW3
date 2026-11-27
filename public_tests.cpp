#include "test_support.hpp"

void ll() { directCase({30,20,10},"LL","20 10 # # 30 # #",{"LL",30,20,10}); }
void lr() { directCase({30,10,20},"LR","20 10 # # 30 # #",{"LR",30,10,20}); }
void rl() { directCase({10,30,20},"RL","20 10 # # 30 # #",{"RL",10,30,20}); }
void rr() { directCase({10,20,30},"RR","20 10 # # 30 # #",{"RR",10,20,30}); }
void insertSingle() {
    for (auto keys:std::vector<std::vector<int>>{{30,20,10},{10,20,30}}) {
        ATree t; Pairs m;
        add(t,m,keys[0],300); checkTrace(t,{});
        add(t,m,keys[1],200); checkTrace(t,{});
        add(t,m,keys[2],100);
        checkTrace(t,{{keys[0]==30?"LL":"RR",keys[0],keys[1],keys[2]}});
        require(preorder(AA::root(t))=="20:2 10:1 # # 30:1 # #","single rotation shape");
    }
}
void insertDouble() {
    for (auto keys:std::vector<std::vector<int>>{{30,10,20},{10,30,20}}) {
        ATree t; Pairs m;
        addKeys(t,m,keys);
        checkTrace(t,{{keys[0]==30?"LR":"RL",keys[0],keys[1],keys[2]}});
        require(preorder(AA::root(t))=="20:2 10:1 # # 30:1 # #","double rotation shape");
    }
}
void deletionTie() {
    ATree t; Pairs m; addKeys(t,m,{4,2,5,1,3});
    deleteKey(t,m,5); checkTrace(t,{{"LL",4,2,1}});
    require(preorder(AA::root(t))=="2:3 1:1 # # 4:2 3:1 # # #","deletion tie shape");
}
void deletionCascade() {
    ATree t; Pairs m; addKeys(t,m,{5,2,8,1,3,7,10,4,6,9,11,12});
    deleteKey(t,m,1); checkTrace(t,{{"RR",2,3,4},{"RR",5,8,10}});
    require(preorder(AA::root(t))=="8:4 5:3 3:2 2:1 # # 4:1 # # 7:2 6:1 # # # 10:3 9:1 # # 11:2 # 12:1 # #","cascade shape");
}
void deletionIterator() {
    ATree t; Pairs m; addKeys(t,m,{4,2,6,1,3,5,7});
    auto p=t.find(4); auto id=AA::id(AA::position(t,p));
    deleteIterator(t,m,p);
    require(t.find(4)==t.end(),"deleted key still present");
    require(AA::id(AA::position(t,t.find(5)))==id,"must copy successor into target position");
    checkTrace(t,{});
    while(!t.empty()) deleteIterator(t,m,t.begin());
    require(t.begin()==t.end(),"empty begin/end mismatch");
    expectNonexistent([&]{t.erase(t.end());});
}
void validator() {
    ATree t;
    require(t.validateAVL(),"empty tree should be valid");
    // Build a valid fixture without depending on the student rebalancer.
    auto& base=static_cast<SearchTree<AVLEntry<TestEntry>>&>(t);
    for(int k:{2,1,3}) base.insert(k,k);
    auto r=AA::root(t);
    AA::changeHeight(r.left(),1); AA::changeHeight(r.right(),1); AA::changeHeight(r,2);
    require(t.validateAVL(),"valid tree rejected");
    auto root=AA::root(t);
    AA::changeHeight(root,99);
    require(!t.validateAVL(),"bad stored height accepted");
    AA::changeHeight(root,2);
    require(t.validateAVL(),"restored tree rejected");
}
int main(int argc,char** argv) {
    return runCases({{"restructure_ll",ll},{"restructure_lr",lr},{"restructure_rl",rl},{"restructure_rr",rr},
        {"insert_single",insertSingle},{"insert_double",insertDouble},{"delete_tie",deletionTie},
        {"delete_cascade",deletionCascade},{"delete_iterator",deletionIterator},{"validator",validator}},argc,argv);
}
