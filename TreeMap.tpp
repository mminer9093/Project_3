// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Makoa Miner
// SDSU ID: 133675773
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <stdexcept>

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {     // ~ is differnce between destructor and constructor, runs auto when object is destroyed
    destroy(root_);     // calls below helper function
}
    // TODO
    //      deconstructor, recursive call with post order traversal L->R->Root

template <std::totally_ordered K, class V>
void TreeMap<K, V>::destroy(Node* node) {       // node is the root of the subtree being destroyed
    if (node == nullptr) {
        return;
    }

    destroy(node->left);        // uses post order because it deletes the root last which keeps the pointers to children
    destroy(node->right);
    delete node;
}
    // END TODO --------------------------------------------------------------------------------------------------------



// START isRed HELPER --------------------------------------------------------------------------------------------------
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(Node* node) const {
    return node != nullptr && node->color == Color::Red;        // checks that node is valid and red before returning
}
// END isRed HELPER ----------------------------------------------------------------------------------------------------



// START rotateLeft HELPER ---------------------------------------------------------------------------------------------
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateLeft(Node* node) {
                                        // node = root of subtree that caused problem
    Node* newRoot = node->right;        // saves right child of node (no rotation yet) as newRoot
    node->right = newRoot->left;        // makes right child of node left child of newRoot
    newRoot->left = node;               // makes newRoot have left subtree of node which has the above right subtree

    newRoot->color = node->color;       // adjust the colors as needed
    node->color = Color::Red;

    return newRoot;
}
// END rotateLeft HELPER -----------------------------------------------------------------------------------------------



// START rotateRight HELPER ---------------------------------------------------------------------------------------------
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateRight(Node* node) {
                                        // node = root of subtree that caused problem
    Node* newRoot = node->left;        // saves left child of node (no rotation yet) as newRoot
    node->left = newRoot->right;       // makes left child of node right child of newRoot
    newRoot->right = node;             // makes newRoot have right subtree of node which has the above left subtree

    newRoot->color = node->color;      // adjust the colors as needed
    node->color = Color::Red;

    return newRoot;
}
// END rotateRight HELPER -----------------------------------------------------------------------------------------------



// START flipColors HELPER ---------------------------------------------------------------------------------------------
template <std::totally_ordered K, class V>
void TreeMap<K, V>::flipColors(Node* node) {        // if black node has two red children
    node->color = Color::Red;                       // flips node to red and children to black
    node->left->color = Color::Black;
    node->right->color = Color::Black;
}
// END flipColors HELPER -----------------------------------------------------------------------------------------------


// START insert HELPER -------------------------------------------------------------------------------------------------
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::insert(Node* node, const K& key, const V& value, bool& inserted) {
    if (node == nullptr) {      // if subtree = empty insert new Node with left/right child = nullptr
        inserted = true;
        return new Node{key, value, Color::Red, nullptr, nullptr};
    }
    if (key < node->key) {      // if key smaller than node insert to left subtree
        node->left = insert(node->left, key, value, inserted);
    } else if (node->key < key) {       // if key larger than node insert to right subtree
        node->right = insert(node->right, key, value, inserted);
    } else {        // keys are same value = no node inserted
        node->value = value;
        inserted = false;
        return node;
    }
    // LLRB fixes
    if (isRed(node->right) && !isRed(node->left)) {     // red leaning right right
        node = rotateLeft(node);
    }
    if (isRed(node->left) && isRed(node->left->left)) {     // 2 consecutive red leaning left
        node = rotateRight(node);
    }
    if (isRed(node->left) && isRed(node->right)) {      // both children red
        flipColors(node);
    }
    return node;
}
// END insert HELPER ---------------------------------------------------------------------------------------------------



template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    // TODO
    //

    bool inserted = false;      // check if node inserted

    root_ = insert(root_, key, value, inserted);        // inserted is pass by reference
    root_->color = Color::Black;        // makes the root of the tree black to follow RBT rules

    if (inserted) {
        size_++;
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    return inserted;
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    // TODO

    Node* current = root_;
    while (current != nullptr) {
        if (key == current->key) {
            return current->value;
        } else if (key < current->key) {        // recursively check left subtree
            current = current->left;
        } else {                                // recursively check right subtree
            current = current->right;
        }
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    return std::nullopt;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    // TODO

    Node* current = root_;
    while (current != nullptr) {
        if (key == current->key) {
            return true;
        } else if (key < current->key) {        // recursively check left subtree
            current = current->left;
        } else {                                // recursively check right subtree
            current = current->right;
        }
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    return false;
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}



// START height HELPER -------------------------------------------------------------------------------------------------
template <std::totally_ordered K, class V>
int TreeMap<K, V>::height(Node* node) const {
    if (node == nullptr) {      // checks if tree is empty
        return -1;
    }
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);       // +1 for root then if left > right use left
                                                                            // otherwise (:) use right
}
// END height HELPER ---------------------------------------------------------------------------------------------------



template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    // TODO

    return height(root_);
    // END TODO --------------------------------------------------------------------------------------------------------
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    // TODO

    std::optional<K> tempKey;       // tempKey that is <= given key
    Node* current = root_;

    while (current != nullptr) {
        if (key == current->key) {
            return current->key;
        } else if (key < current->key) {        // check left subtree
            current = current->left;
        } else {                                // check right subtree
            tempKey = current->key;
            current = current->right;
        }
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    return tempKey;
}



// START findKeys HELPER -----------------------------------------------------------------------------------------------
template <std::totally_ordered K, class V>
void TreeMap<K, V>::findKeys(Node* node, std::vector<K>& result) const {
    if (node == nullptr) {
        return;
    }
    findKeys(node->left, result);       // go through and adds left subtree
    result.push_back(node->key);           // adds root/current key to stack
    findKeys(node->right, result);      // go through and adds right subtree
}
// END findKeys HELPER -------------------------------------------------------------------------------------------------



template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    // TODO

    std::vector<K> result;
    findKeys(root_, result);
    return result;      // gets keys in ascending order (in order, L->root->R)
    // END TODO --------------------------------------------------------------------------------------------------------
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
