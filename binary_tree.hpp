#pragma once
#include <stdexcept>
#include <unordered_set>

template<class E> struct TreeTestAccess;

template<class E>
class BinaryTree {
    struct Node {
        E entry{};
        Node* parent = nullptr;
        Node* left = nullptr;
        Node* right = nullptr;
    };
    Node* root_ = nullptr;
    // The ownership registry is independent of links; even a malformed tree
    // can be destroyed without following a cycle or freeing a node twice.
    std::unordered_set<Node*> owned_;
    Node* allocate() {
        Node* p = new Node;
        try { owned_.insert(p); } catch (...) { delete p; throw; }
        return p;
    }
    void release(Node* p) { owned_.erase(p); delete p; }
public:
    class Position {
        Node* p_ = nullptr;
        explicit Position(Node* p) : p_(p) {}
        friend class BinaryTree<E>;
        friend struct TreeTestAccess<E>;
    public:
        Position() = default;
        E& operator*() const { return p_->entry; }
        E* operator->() const { return &p_->entry; }
        bool operator==(const Position& v) const { return p_ == v.p_; }
        Position left() const { return Position(p_->left); }
        Position right() const { return Position(p_->right); }
        Position parent() const { return Position(p_->parent); }
        bool isExternal() const { return !p_->left && !p_->right; }
        bool isInternal() const { return !isExternal(); }
    };
    BinaryTree() = default;
    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;
    ~BinaryTree() { for (Node* p : owned_) delete p; }
    Position root() const { return Position(root_); }
    void addRoot() { root_ = allocate(); }
    void expandExternal(Position v) {
        if (!v.isExternal()) throw std::logic_error("expected external node");
        Node* l = allocate();
        Node* r = allocate();
        linkLeft(v, Position(l));
        linkRight(v, Position(r));
    }
    // These operations overwrite one child link and set the child's parent.
    // They do not detach the child from its previous parent or delete anything.
    void linkLeft(Position p, Position c) { p.p_->left = c.p_; c.p_->parent = p.p_; }
    void linkRight(Position p, Position c) { p.p_->right = c.p_; c.p_->parent = p.p_; }
    Position removeAboveExternal(Position w) {
        Node* z = w.p_;
        if (!w.isExternal() || !z->parent || !z->parent->parent)
            throw std::logic_error("invalid removeAboveExternal");
        Node* v = z->parent;
        Node* g = v->parent;
        Node* s = (v->left == z ? v->right : v->left);
        if (g->left == v) linkLeft(Position(g), Position(s));
        else linkRight(Position(g), Position(s));
        release(z);
        release(v);
        return Position(s);
    }
private:
    friend struct TreeTestAccess<E>;
};
