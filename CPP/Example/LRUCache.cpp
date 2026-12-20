#include <iostream>
#include <unordered_map>
using namespace std;

// Node of a doubly linked list
struct Node {
    int key;
    int value;
    Node* prev;
    Node* next;
    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

// Abstract base class Cache
class Cache {
public:
    // map key to node in the linked list
    unordered_map<int, Node*> mp;
    // capacity
    int cp;
    // pointers to head (most recently used) and tail (least recently used)
    Node* head;
    Node* tail;

    Cache(int capacity) : cp(capacity), head(nullptr), tail(nullptr) {}
    virtual ~Cache() {
        // clean up all nodes
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    // Insert or update a key-value pair
    virtual void set(int key, int value) = 0;
    // Retrieve the value for a key, or -1 if not present
    virtual int get(int key) = 0;
protected:
    // Helper: move a node to the front (most recently used)
    void moveToFront(Node* node) {
        if (node == head) return; // already at front
        // detach node
        if (node->prev) node->prev->next = node->next;
        if (node->next) node->next->prev = node->prev;
        // update tail if needed
        if (node == tail) tail = node->prev;
        // place node at front
        node->prev = nullptr;
        node->next = head;
        if (head) head->prev = node;
        head = node;
        if (!tail) tail = head; // first node case
    }

    // Helper: remove the least recently used node (tail)
    void evictLRU() {
        if (!tail) return;
        // remove from map
        mp.erase(tail->key);
        Node* toDel = tail;
        // update tail pointer
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr; // list became empty
        delete toDel;
    }
};

// Concrete LRUCache implementation
class LRUCache : public Cache {
public:
    LRUCache(int capacity) : Cache(capacity) {}
    ~LRUCache() override = default;

    void set(int key, int value) override {
        auto it = mp.find(key);
        if (it != mp.end()) {
            // key exists, update value and move to front
            Node* node = it->second;
            node->value = value;
            moveToFront(node);
        } else {
            // new key
            if ((int)mp.size() >= cp) {
                // cache is full, evict LRU
                evictLRU();
            }
            // create new node and insert at front
            Node* node = new Node(key, value);
            node->next = head;
            if (head) head->prev = node;
            head = node;
            if (!tail) tail = node;
            mp[key] = node;
        }
    }

    int get(int key) override {
        auto it = mp.find(key);
        if (it == mp.end()) return -1; // cache miss
        Node* node = it->second;
        // move accessed node to front (most recent)
        moveToFront(node);
        return node->value;
    }
};

// Simple driver for testing – reads commands from stdin
int main() {
    int n, capacity;
    if (!(cin >> n >> capacity)) return 0;
    LRUCache cache(capacity);
    for (int i = 0; i < n; ++i) {
        string cmd;
        cin >> cmd;
        if (cmd == "set") {
            int key, val;
            cin >> key >> val;
            cache.set(key, val);
        } else if (cmd == "get") {
            int key;
            cin >> key;
            cout << cache.get(key) << "\n";
        }
    }
    return 0;
}
