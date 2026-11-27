#pragma once
#include "entry.hpp"
#include "binary_tree.hpp"
#include "trace.hpp"
#include <stdexcept>
#include <vector>

class NonexistentElement : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

template<class E>
class SearchTree {
public:
    using K = typename E::Key;
    using V = typename E::Value;
protected:
    using TPos = typename BinaryTree<E>::Position;
public:
    class Iterator {
        TPos v;
        friend class SearchTree<E>;
        explicit Iterator(const TPos& p) : v(p) {}
    public:
        const E& operator*() const { return *v; }
        E& operator*() { return *v; }
        bool operator==(const Iterator& p) const { return v == p.v; }
        Iterator& operator++() {
            TPos w = v.right();
            if (w.isInternal()) {
                do { v = w; w = w.left(); } while (w.isInternal());
            } else {
                w = v.parent();
                while (v == w.right()) { v = w; w = w.parent(); }
                v = w;
            }
            return *this;
        }
    };
    SearchTree() { T.addRoot(); T.expandExternal(T.root()); }
    int size() const { return n; }
    bool empty() const { return n == 0; }
    Iterator begin() {
        TPos v = root();
        while (v.isInternal()) v = v.left();
        return Iterator(v.parent());
    }
    Iterator end() { return Iterator(T.root()); }
    Iterator find(const K& k) {
        TPos v = finder(k, root());
        return v.isExternal() ? end() : Iterator(v);
    }
    Iterator insert(const K& k, const V& x) {
        clearTrace();
        return iteratorAt(inserter(k, x));
    }
    void erase(const K& k) {
        clearTrace();
        TPos v = finder(k, root());
        if (v.isExternal()) throw NonexistentElement("Erase of nonexistent");
        eraser(v);
    }
    void erase(const Iterator& p) {
        clearTrace();
        if (p == end()) throw NonexistentElement("Erase of end iterator");
        eraser(positionOf(p));
    }
    const std::vector<RestructureEvent<K>>& trace() const { return events_; }
protected:
    TPos root() const { return T.root().left(); }
    TPos positionOf(const Iterator& p) const { return p.v; }
    Iterator iteratorAt(const TPos& p) const { return Iterator(p); }
    void clearTrace() { events_.clear(); }
    TPos finder(const K& k, TPos v) const {
        while (v.isInternal()) {
            if (k < v->key()) v = v.left();
            else if (v->key() < k) v = v.right();
            else break;
        }
        return v;
    }
    TPos inserter(const K& k, const V& x) {
        TPos v = finder(k, root());
        while (v.isInternal()) v = finder(k, v.right());
        T.expandExternal(v);
        v->setKey(k); v->setValue(x); ++n;
        return v;
    }
    TPos eraser(TPos v) {
        TPos w;
        if (v.left().isExternal()) w = v.left();
        else if (v.right().isExternal()) w = v.right();
        else {
            w = v.right();
            do { w = w.left(); } while (w.isInternal());
            TPos u = w.parent();
            v->setKey(u->key()); v->setValue(u->value());
        }
        --n;
        return T.removeAboveExternal(w);
    }
    void linkLeft(TPos p, TPos c) { T.linkLeft(p, c); }
    void linkRight(TPos p, TPos c) { T.linkRight(p, c); }
    // The wrapper records the original relationship, not the resulting shape.
    TPos restructure(const TPos& x) {
        TPos y = x.parent(), z = y.parent();
        std::string kind;
        kind += (y == z.left() ? 'L' : 'R');
        kind += (x == y.left() ? 'L' : 'R');
        events_.push_back({kind, z->key(), y->key(), x->key()});
        return restructureImpl(x);
    }
private:
    BinaryTree<E> T;
    int n = 0;
    std::vector<RestructureEvent<K>> events_;
    friend struct TreeTestAccess<E>;
    TPos restructureImpl(const TPos& x) {
        // BEGIN TODO 1
        TPos y = x.parent();
        TPos z = y.parent();
        TPos p = z.parent(); //p->z->y->x，p可能為哨兵

        if (y == z.left()){ //L型   
            if (x == y.left()){ //LL
                TPos a = x.left();
                TPos b = x.right();
                TPos c = y.right();
                TPos d = z.right();
                linkLeft(y,x);     //模擬後的結果直接重接
                linkRight(y,z);
                linkLeft(x,a);
                linkRight(x,b);
                linkLeft(z,c);
                linkRight(z,d);
                if (p.left() == z){linkLeft(p,y);}
                else {linkRight(p,y);}
                return y;

            }
            else{ //LR
                TPos a = y.left();
                TPos b = x.left();
                TPos c = x.right();
                TPos d = z.right();
                linkLeft(x,y);
                linkRight(x,z);
                linkLeft(y,a);
                linkRight(y,b);
                linkLeft(z,c);
                linkRight(z,d);
                if (p.left() == z){linkLeft(p,x);}
                else {linkRight(p,x);}
                return x;

            }
        }
        else{ //R型
            if (x == y.right()){ //RR
                TPos a = z.left();
                TPos b = y.left();
                TPos c = x.left();
                TPos d = x.right();
                linkLeft(y,z);
                linkRight(y,x);
                linkLeft(z,a);
                linkRight(z,b);
                linkLeft(x,c);
                linkRight(x,d);
                if (p.left() == z){linkLeft(p,y);}
                else {linkRight(p,y);}
                return y;
            }
            else{ //RL
                TPos a = z.left();
                TPos b = x.left();
                TPos c = x.right();
                TPos d = y.right();
                linkLeft(x,z);
                linkRight(x,y);
                linkLeft(z,a);
                linkRight(z,b);
                linkLeft(y,c);
                linkRight(y,d);
                if (p.left() == z){linkLeft(p,x);}
                else {linkRight(p,x);}
                return x;
            }
        }

        
        //(void)x;
        //throw std::logic_error("TODO 1: restructureImpl");
        // END TODO 1
    }
    // BEGIN SEARCHTREE PRIVATE HELPERS
    // END SEARCHTREE PRIVATE HELPERS
};
