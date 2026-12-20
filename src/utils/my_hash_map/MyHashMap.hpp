#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

#include "src/utils/my_vector/MyVector.hpp"


template <class K, class V>
class MyHashMap {
private:
    MyVector<MyVector<K>> keys;
    MyVector<MyVector<V>> values;
    size_t size = 0;

    size_t getBucketIndex(const K& key) const;
    bool find(const K& key, size_t& bucketIndex, size_t& index) const;
    void rehash(const size_t newCountOfBuckets);
    void ensureCapacityForOneMore();

public:
    V& operator [] (const K& key);
    const V& operator [] (const K& key) const;

    bool contains(const K& key) const;
    void remove(const K& key);
    void clear();
    bool isEmpty() const;

    size_t getSize() const;
    MyVector<K> getKeys() const;
};


template <class K, class V>
size_t MyHashMap<K, V>::getBucketIndex(const K& key) const {
    return key.getHash() % this->keys.getSize();
}

template <class K, class V>
bool MyHashMap<K, V>::find(const K& key, size_t& bucketIndex,
    size_t& index) const {
    // an empty map has no buckets yet so there is nothing to search
    if (this->keys.isEmpty()) {
        return false;
    }

    // scanning the bucket of the key for an equal key
    bucketIndex = this->getBucketIndex(key);
    const MyVector<K>& bucketKeys = this->keys[bucketIndex];
    for (index = 0; index < bucketKeys.getSize(); index++) {
        if (bucketKeys[index] == key) {
            return true;
        }
    }

    return false;
}

template <class K, class V>
void MyHashMap<K, V>::rehash(const size_t newCountOfBuckets) {
    // creating the new empty buckets
    MyVector<MyVector<K>> newKeys(newCountOfBuckets);
    MyVector<MyVector<V>> newValues(newCountOfBuckets);
    for (size_t b = 0; b < newCountOfBuckets; b++) {
        newKeys.pushBack(MyVector<K>());
        newValues.pushBack(MyVector<V>());
    }

    // redistributing every key and value by its hash modulo the new count of buckets
    for (size_t b = 0; b < this->keys.getSize(); b++) {
        const MyVector<K>& bucketKeys = this->keys[b];
        const MyVector<V>& bucketValues = this->values[b];
        for (size_t i = 0; i < bucketKeys.getSize(); i++) {
            const size_t newBucketIndex =
                bucketKeys[i].getHash() % newCountOfBuckets;
            newKeys[newBucketIndex].pushBack(bucketKeys[i]);
            newValues[newBucketIndex].pushBack(bucketValues[i]);
        }
    }

    // replacing the old buckets only after the new ones are fully built
    this->keys = std::move(newKeys);
    this->values = std::move(newValues);
}

template <class K, class V>
void MyHashMap<K, V>::ensureCapacityForOneMore() {
    const size_t countOfBuckets = this->keys.getSize();
    // doubling the buckets when the load factor would exceed 3/4 and starting with 16
    if (countOfBuckets == 0 || (this->size + 1) * 4 > countOfBuckets * 3) {
        this->rehash(countOfBuckets == 0 ? 16 : countOfBuckets * 2);
    }
}

template <class K, class V>
V& MyHashMap<K, V>::operator [] (const K& key) {
    size_t bucketIndex = 0;
    size_t index = 0;
    // returning the existing value when the key is already present
    if (this->find(key, bucketIndex, index)) {
        return this->values[bucketIndex][index];
    }

    // inserting a default value for a missing key
    this->ensureCapacityForOneMore();

    // recomputing the bucket because rehashing may have changed it
    bucketIndex = this->getBucketIndex(key);
    MyVector<K>& bucketKeys = this->keys[bucketIndex];
    MyVector<V>& bucketValues = this->values[bucketIndex];

    bucketKeys.pushBack(key);
    // removing the key again if adding the value fails so both buckets stay aligned
    try {
        bucketValues.pushBack(V());
    } catch (...) {
        bucketKeys.popBack();
        throw;
    }

    this->size += 1;
    return bucketValues[bucketValues.getSize() - 1];
}

template <class K, class V>
const V& MyHashMap<K, V>::operator [] (const K& key) const {
    size_t bucketIndex = 0;
    size_t index = 0;
    if (!this->find(key, bucketIndex, index)) {
        throw std::out_of_range("MyHashMap key not found");
    }

    return this->values[bucketIndex][index];
}

template <class K, class V>
bool MyHashMap<K, V>::contains(const K& key) const {
    size_t bucketIndex = 0;
    size_t index = 0;
    return this->find(key, bucketIndex, index);
}

template <class K, class V>
void MyHashMap<K, V>::remove(const K& key) {
    size_t bucketIndex = 0;
    size_t index = 0;
    if (!this->find(key, bucketIndex, index)) {
        throw std::out_of_range("MyHashMap key not found");
    }

    MyVector<K>& bucketKeys = this->keys[bucketIndex];
    MyVector<V>& bucketValues = this->values[bucketIndex];
    // swapping with the last element so the removal is a cheap pop
    const size_t last = bucketKeys.getSize() - 1;
    if (index != last) {
        std::swap(bucketKeys[index], bucketKeys[last]);
        std::swap(bucketValues[index], bucketValues[last]);
    }

    bucketKeys.popBack();
    bucketValues.popBack();
    this->size -= 1;
}

template <class K, class V>
void MyHashMap<K, V>::clear() {
    this->keys = MyVector<MyVector<K>>();
    this->values = MyVector<MyVector<V>>();
    this->size = 0;
}

template <class K, class V>
bool MyHashMap<K, V>::isEmpty() const {
    return this->size == 0;
}

template <class K, class V>
size_t MyHashMap<K, V>::getSize() const {
    return this->size;
}

template <class K, class V>
MyVector<K> MyHashMap<K, V>::getKeys() const {
    MyVector<K> result(this->size);
    for (size_t b = 0; b < this->keys.getSize(); b++) {
        const MyVector<K>& bucketKeys = this->keys[b];
        for (size_t i = 0; i < bucketKeys.getSize(); i++) {
            result.pushBack(bucketKeys[i]);
        }
    }

    return result;
}
