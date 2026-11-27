#pragma once

template<class K, class V>
class Entry {
    K key_{};
    V value_{};
public:
    using Key = K;
    using Value = V;
    Entry(const K& k = K(), const V& v = V()) : key_(k), value_(v) {}
    const K& key() const { return key_; }
    const V& value() const { return value_; }
    void setKey(const K& k) { key_ = k; }
    void setValue(const V& v) { value_ = v; }
};
