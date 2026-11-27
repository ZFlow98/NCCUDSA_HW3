#pragma once
#include "avl_tree.hpp"
#include <algorithm>
#include <functional>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

inline void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

// Instructor-only access to the actual linked nodes. The public test code
// uses this same inspector; do not modify it or call it from your TODOs.
template<class E>
struct TreeTestAccess {
    using ST = SearchTree<E>;
    using P = typename BinaryTree<E>::Position;
    using Node = typename BinaryTree<E>::Node;
    static P root(const ST& t) { return t.root(); }
    static P position(const ST& t, const typename ST::Iterator& it) { return t.positionOf(it); }
    static P restructure(ST& t, P x) { t.clearTrace(); return t.restructure(x); }
    static int storedHeight(P p) { return p->height(); }
    static void changeHeight(P p, int h) { p->setHeight(h); }
    static const void* id(P p) { return p.p_; }
    static void checkLinks(const ST& t) {
        const auto& owned = t.T.owned_;
        Node* s = t.T.root_;
        require(s && owned.contains(s), "missing super root");
        require(!s->parent, "super root has a parent");
        require(s->left && s->right && owned.contains(s->left) && owned.contains(s->right), "bad super-root children");
        require(!s->right->left && !s->right->right, "super-root right child must remain external");
        std::unordered_set<Node*> seen;
        int count = 0;
        std::function<void(Node*,Node*)> walk = [&](Node* v, Node* p) {
            require(v && owned.contains(v), "missing or non-owned node");
            require(seen.insert(v).second, "cycle or shared node");
            require(v->parent == p, "incorrect parent pointer");
            require(bool(v->left) == bool(v->right), "node has only one child pointer");
            if (v->left) { if (v != s) ++count; walk(v->left,v); walk(v->right,v); }
        };
        walk(s,nullptr);
        require(seen.size() == owned.size(), "unreachable allocated node");
        require(count == t.size(), "incorrect size");
        require(owned.size() == 2 * static_cast<std::size_t>(count) + 3, "incorrect external-node count");
    }
};

using TestEntry = Entry<int,int>;
using ATree = AVLTree<TestEntry>;
using BTree = SearchTree<TestEntry>;
using AA = TreeTestAccess<AVLEntry<TestEntry>>;
using BA = TreeTestAccess<TestEntry>;
using Event = RestructureEvent<int>;
using Pairs = std::vector<std::pair<int,int>>;

template<class P>
void collectPairs(P p, Pairs& out) {
    if (p.isExternal()) return;
    collectPairs(p.left(),out);
    out.emplace_back(p->key(),p->value());
    collectPairs(p.right(),out);
}

template<class Tree, class Access>
Pairs treePairs(Tree& t) {
    Pairs out;
    collectPairs(Access::root(t),out);
    return out;
}

template<class Tree>
Pairs iteratorPairs(Tree& t) {
    Pairs out;
    for (auto it=t.begin(); it!=t.end(); ++it) {
        require(out.size() < static_cast<std::size_t>(t.size()), "iterator did not reach end");
        out.emplace_back((*it).key(),(*it).value());
    }
    return out;
}
inline void checkOrder(const Pairs& p) {
    for (std::size_t i=1;i<p.size();++i) require(p[i-1].first<=p[i].first,"BST ordering violated");
}
inline int inspectAVL(AA::P p) {
    if (p.isExternal()) return 0;
    int l=inspectAVL(p.left()), r=inspectAVL(p.right());
    require(l-r>=-1 && l-r<=1,"AVL balance violated");
    int h=1+std::max(l,r);
    require(AA::storedHeight(p)==h,"incorrect stored height");
    return h;
}
inline void checkAVL(ATree& t, Pairs expected) {
    AA::checkLinks(t);
    inspectAVL(AA::root(t));
    auto got=treePairs<ATree,AA>(t);
    checkOrder(got);
    require(iteratorPairs(t)==got,"iterator order or end incorrect");
    std::sort(got.begin(),got.end());
    std::sort(expected.begin(),expected.end());
    require(got==expected,"wrong key-value contents");
    require(t.empty()==expected.empty(),"incorrect empty()");
}
inline std::string preorder(AA::P p) {
    if (p.isExternal()) return "#";
    return std::to_string(p->key())+":"+std::to_string(AA::storedHeight(p))+" "+preorder(p.left())+" "+preorder(p.right());
}
inline std::string bstPreorder(BA::P p) {
    if (p.isExternal()) return "#";
    return std::to_string(p->key())+" "+bstPreorder(p.left())+" "+bstPreorder(p.right());
}
inline void checkTrace(const ATree& t, const std::vector<Event>& expected) {
    require(t.trace()==expected,"incorrect restructuring trace");
}
inline void add(ATree& t, Pairs& model, int k, int value) {
    auto p=t.insert(k,value);
    model.emplace_back(k,value);
    checkAVL(t,model);
    require((*p).key()==k && (*p).value()==value,"insert iterator does not identify inserted entry");
    require(t.trace().size()<=1,"insertion used more than one restructuring");
}
inline void addKeys(ATree& t, Pairs& model, const std::vector<int>& keys) {
    for(int k:keys) add(t,model,k,k);
}
inline void deleteKey(ATree& t, Pairs& model, int k) {
    auto it=t.find(k);
    require(it!=t.end(),"key missing before deletion");
    std::pair<int,int> target{(*it).key(),(*it).value()};
    auto m=std::find(model.begin(),model.end(),target);
    require(m!=model.end(),"model entry missing");
    t.erase(k);
    model.erase(m);
    checkAVL(t,model);
}
inline void deleteIterator(ATree& t, Pairs& model, ATree::Iterator it) {
    std::pair<int,int> target{(*it).key(),(*it).value()};
    auto m=std::find(model.begin(),model.end(),target);
    require(m!=model.end(),"model entry missing");
    t.erase(it);
    model.erase(m);
    checkAVL(t,model);
}
inline void expectNonexistent(const std::function<void()>& f) {
    bool caught=false;
    try { f(); } catch(const NonexistentElement&) { caught=true; }
    require(caught,"expected NonexistentElement");
}

// Inorder of ALL nodes includes the distinct external positions.
inline void collectIds(BA::P p, std::vector<const void*>& ids) {
    if(p.isInternal()) collectIds(p.left(),ids);
    ids.push_back(BA::id(p));
    if(p.isInternal()) collectIds(p.right(),ids);
}
inline void directCase(const std::vector<int>& keys, const std::string& path,
                       const std::string& after, const Event& event) {
    BTree t;
    int value=100;
    for(int k:keys) t.insert(k,value++);
    BA::checkLinks(t);
    auto x=BA::root(t);
    for(char side:path) x=(side=='L'?x.left():x.right());
    auto y=x.parent(), z=y.parent(), g=z.parent();
    bool left=(z==g.left());
    auto expectedRoot=(event.kind=="LL"||event.kind=="RR")?y:x;
    auto before=treePairs<BTree,BA>(t);
    std::vector<const void*> idsBefore,idsAfter;
    collectIds(BA::root(t),idsBefore);
    auto result=BA::restructure(t,x);
    BA::checkLinks(t);
    collectIds(BA::root(t),idsAfter);
    require(idsBefore==idsAfter,"node identities/inorder positions changed");
    require(treePairs<BTree,BA>(t)==before,"entries changed or lost");
    require(iteratorPairs(t)==before,"iterator traversal changed");
    require(result==expectedRoot && result==(left?g.left():g.right()),"wrong new subtree root");
    require(t.trace()==std::vector<Event>{event},"wrong trace");
    require(bstPreorder(BA::root(t))==after,"wrong restructured shape");
}

using TestFunction=void(*)();
struct TestCase { const char* name; TestFunction run; };
inline int runCases(const std::vector<TestCase>& tests, int argc, char** argv) {
    if(argc!=2) {
        std::cerr<<"Usage: "<<argv[0]<<" <case|list>\n";
        return 2;
    }
    std::string choice=argv[1];
    if(choice=="list") { for(auto c:tests) std::cout<<c.name<<'\n'; return 0; }
    for(auto c:tests) if(choice==c.name) {
        try { c.run(); std::cout<<"PASS "<<c.name<<'\n'; return 0; }
        catch(const std::exception& e) { std::cerr<<"FAIL "<<c.name<<": "<<e.what()<<'\n'; return 1; }
        catch(...) { std::cerr<<"FAIL "<<c.name<<": unknown exception\n"; return 1; }
    }
    std::cerr<<"Unknown test: "<<choice<<'\n'; return 2;
}
