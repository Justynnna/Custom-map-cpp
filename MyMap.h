#ifndef MAP_MYMAP_H
#define MAP_MYMAP_H

#include <iostream>
#include <string>
#include <sstream>

template <typename K, typename V>
class Node {
public:
    K key;
    V value;
    Node* next;

    Node(const K& key_k, const V& value_v) : key(key_k), value(value_v), next(nullptr) {}

    std::string print() const {
        std::stringstream ss;
        ss << "[" << key << ": " << value << "]";
        return ss.str();
    }
};

template <typename K, typename V>
class Proxy;

template <typename K, typename V>
class Map {
    Node<K, V>* head;
public:
    Map() : head(nullptr) {}

    // Destructor to clean up the linked list memory
    ~Map() {
        clear();
    }

    // Rule of Three: Disallow copying to prevent double-free memory crashes
    Map(const Map&) = delete;
    Map& operator=(const Map&) = delete;

    // Rule of Five: Allow moving resources (optional but recommended)
    Map(Map&& other) noexcept : head(other.head) { other.head = nullptr; }
    Map& operator=(Map&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            other.head = nullptr;
        }
        return *this;
    }

    class iterator {
        Node<K,V>* current;
    public:
        iterator(Node<K,V>* p) : current(p) {}

        iterator operator++(int) {
            iterator temp = *this;
            if (current) current = current->next;
            return temp;
        }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        Node<K,V>* operator->() {
            return current;
        }

        Node<K,V>& operator*() {
            return *current;
        }
    };

    iterator begin() { return iterator(head); }
    iterator end() { return iterator(nullptr); }

    Proxy<K,V> operator[](const K& key);

    // Returns pointer to the node if key exists, otherwise nullptr
    Node<K,V>* find_node(const K& key) const {
        Node<K,V>* current = head;
        while (current) {
            if (current->key == key) return current;
            current = current->next;
        }
        return nullptr;
    }

    // Updates value if key exists, or inserts a new node at the beginning
    void set_value(const K& k, const V& v) {
        Node<K,V>* el = find_node(k);
        if (el) {
            el->value = v;
        } else {
            Node<K,V>* nuevo = new Node<K,V>(k, v);
            nuevo->next = head;
            head = nuevo;
        }
    }

    // Updates value if key exists, or appends a new node at the end
    void append(const K& k, const V& v) {
        Node<K,V>* el = find_node(k);
        if (el) {
            el->value = v;
        } else {
            Node<K,V>* nuevo = new Node<K,V>(k, v);
            if (!head) {
                head = nuevo;
            } else {
                Node<K,V>* current = head;
                while (current->next) current = current->next;
                current->next = nuevo;
            }
        }
    }

private:
    void clear() {
        while (head) {
            Node<K,V>* previous = head;
            head = head->next;
            delete previous;
        }
    }
};

template <typename K, typename V>
class Proxy {
    Map<K,V>& my_map;
    K key;
public:
    Proxy(Map<K,V> &m, const K& key_k) : my_map(m), key(key_k) {}

    // Triggers when doing: map[key] = value
    void operator=(const V& val) {
        my_map.set_value(key, val);
    }

    // Triggers when doing: value = map[key]
    operator V() const {
        Node<K,V>* el = my_map.find_node(key);
        if (el) return el->value;
        return V(); // Returns default value if key not found
    }
};

template <typename K, typename V>
Proxy<K,V> Map<K,V>::operator[](const K& key) {
    return Proxy<K,V>(*this, key);
}

#endif //MAP_MYMAP_H