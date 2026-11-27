#pragma once
#include "search_tree.hpp"
#include <algorithm>
#include <functional>
#include <optional>
#include <limits>
#include <utility>
#include <cmath>
#include <stdexcept>

template<class E> class AVLTree;

template<class E>
class AVLEntry : public E {
    int ht = 0;
protected:
    int height() const { return ht; }
    void setHeight(int h) { ht = h; }
    friend class AVLTree<E>;
    friend struct TreeTestAccess<AVLEntry<E>>;
public:
    using K = typename E::Key;
    using V = typename E::Value;
    AVLEntry(const K& k = K(), const V& v = V()) : E(k, v) {}
};

template<class E>
class AVLTree : public SearchTree<AVLEntry<E>> {
    using ST = SearchTree<AVLEntry<E>>;
protected:
    using TPos = typename ST::TPos;
public:
    using K = typename E::Key;
    using V = typename E::Value;
    using Iterator = typename ST::Iterator;
    Iterator insert(const K& k, const V& x) {
        this->clearTrace();
        TPos v = this->inserter(k, x);
        setHeight(v);
        rebalance(v);
        return this->iteratorAt(v);
    }
    void erase(const K& k) {
        this->clearTrace();
        TPos v = this->finder(k, this->root());
        if (v.isExternal()) throw NonexistentElement("Erase of nonexistent");
        TPos w = this->eraser(v);
        rebalance(w);
    }
    void erase(const Iterator& p) {
        this->clearTrace();
        if (p == this->end()) throw NonexistentElement("Erase of end iterator");
        TPos w = this->eraser(this->positionOf(p));
        rebalance(w);
    }
    bool validateAVL() const {
        // BEGIN TODO 5
        const K* prev = nullptr;
        auto check = [&](auto&& self, const TPos& v) -> int {  //回傳-1或實際高度
            if (v.isExternal()) return 0;
            int l = self(self, v.left());
            if (l < 0) return -1;
            if (prev && v->key() < *prev) return -1; //確保nondecreasing order
            prev = &v->key(); 
            int r = self(self, v.right());
            if (r < 0) return -1;
            if (l - r < -1 || l - r > 1) return -1; //檢查平衡因子
            int h = 1 + std::max(l, r);
            if (v->height() != h) return -1; //height計算正確
            return h;
        };
        return check(check, this->root()) >= 0;
        //throw std::logic_error("TODO 5: validateAVL");
        // END TODO 5
    }
protected:
    int height(const TPos& v) const { return v.isExternal() ? 0 : v->height(); }
    void setHeight(TPos v) {
        v->setHeight(1 + std::max(height(v.left()), height(v.right())));
    }
    bool isBalanced(const TPos& v) const {
        int bal = height(v.left()) - height(v.right());
        return -1 <= bal && bal <= 1;
    }
    TPos tallGrandchild(const TPos& z) const {
        // BEGIN TODO 2
        TPos zl = z.left();
        TPos zr = z.right();
        if (height(zl) >= height(zr)) {
            if (height(zl.left()) >= height(zl.right()))
                return zl.left();
            else
                return zl.right();
        } else {
            if (height(zr.right()) >= height(zr.left())) //等高取同側
                return zr.right();
            else
                return zr.left();
        }
        //(void)z;
        //throw std::logic_error("TODO 2: tallGrandchild");
        // END TODO 2
    }
    void rebalance(const TPos& v) {
        // BEGIN TODO 3
        TPos z = v;
        while (!(z == ST::root())) {
            int old = z->height();
            z = z.parent();
            setHeight(z);
            if (!isBalanced(z)) {
                TPos x = tallGrandchild(z);
                z = this->restructure(x); // 調用AVLTree的父類 ST函數，等價ST::
                setHeight(z.left());
                setHeight(z.right());
                setHeight(z);
            }
            else if (z->height() == old) {
                break; //高度沒變(例如插入節點最多restructure一次)，就不必向上檢查
            }
        }
        //(void)v;
        //throw std::logic_error("TODO 3: rebalance");
        // END TODO 3
    }
private:
    // BEGIN AVL PRIVATE HELPERS
    // END AVL PRIVATE HELPERS
};
