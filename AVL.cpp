#pragma once
#include <memory>
using namespace std;
static int deletedNodes=0;
enum  Key {Left, Right
};
template<class T>

struct Node {
   shared_ptr<T> data;
    int hv;
    Node* parent;
    Node * left;
    Node * right;
    explicit Node(const shared_ptr<T>& data):data(data),hv(0),parent(nullptr),left(nullptr),right(nullptr){}
    ~Node()=default;
};
template<class T>
class AVL {
    void changeHeight(Node<T>* node);
    bool insert_aux(Node<T>* node,const shared_ptr<T>& data);
    void connect(Node<T>* node,const shared_ptr<T>& data,const Key & key);
    bool Isbalance(Node<T>* node) const;
    void fixBalance(Node<T>* node);
    int balanceF(Node<T>* node) const;
    Node<T>* find_aux(Node<T>* node,const T& data)const;
    Node<T>* findNode(Node<T>* node, const T& data);
    void del(Node<T>* node);
    Node<T>* findSuccessor(Node<T>* target);
public:
    Node<T> * root;
    AVL():root(nullptr){}
    void LL(Node<T>* node);
    void RL(Node<T>* node);
    void RR(Node<T>* node);
    void LR(Node<T>* node);
    bool insert(const shared_ptr<T>& data);
    Node<T>* find(const T& data)const;
    bool removeNode(Node<T>* node);
    int inorder(Node<T>* node,int& index, shared_ptr<T>* array, int maxSize);
    void set_new_root(Node<T>* new_root);
    ~AVL();
};
//Rotation part
template<class T>
void AVL<T>:: LL(Node<T> * node) {
    Node<T>* cR = node;//current Root
    Node<T>* RLS=node->left;//ROOT LEFT SON
    Node<T>* RF=node->parent;//ROOT FATHER
    Node<T>* RSRLS=RLS->right;//RIGHT SON ROOT LEFT SON
    //switching
    node->parent=RLS;
    RLS->right=node;
    RLS->parent=RF;
    if (RSRLS!=nullptr)
        RSRLS->parent=node;
    node->left=RSRLS;
    if (RF!=nullptr) {
        if (RF->left == node) {
            RF->left=RLS;
        }
        else
            RF->right=RLS;
    }
    else {
        this->root=RLS;
    }
    //change Values:
    changeHeight(cR);
    changeHeight(RLS);
}
template<class T>
void AVL<T>::RL(Node<T> * node) {
    //setup vars
    Node <T>* LRRS=node->right->left;//left ROOT RIGHT SON
    Node <T>* RF=node->parent;//ROOT FATHER
    Node <T>* LLRRS=LRRS->left;//left left ROOT RIGHT SON
    Node <T>* RLRRS=LRRS->right;//right left ROOT RIGHT SON
    Node <T>* RRS=node->right;//right node son
    //change locations:
    RRS->left=RLRRS;
    node->right=LLRRS;
    LRRS->parent=RF;
    LRRS->left=node;
    LRRS->right=RRS;
    node->parent=LRRS;
    RRS->parent=LRRS;
    if(RLRRS!=nullptr)
        RLRRS->parent=RRS;
    if(LLRRS!=nullptr)
        LLRRS->parent=node;
    if(RF!=nullptr) {
        if (RF->left == node) {
            RF->left=LRRS;
        }
        else
            RF->right=LRRS;
    }else {
        this->root=LRRS;
    }
    //change hieghts:
    changeHeight(node);
    changeHeight(RRS);
    changeHeight(LRRS);
    changeHeight(LLRRS);
}
template<class T>
void AVL<T>:: RR(Node<T> * node) {
    Node<T>* RRS=node->right;//ROOT RIGHT SON
    Node<T>* RF=node->parent;//ROOT FATHER
    Node<T>* LSRRS= nullptr;//LEFT SON ROOT RIGHT SON
    if (RRS!=nullptr)
        LSRRS=RRS->left;
    //switching
    node->parent=RRS;
    RRS->left=node;
    RRS->parent=RF;
    if (LSRRS!=nullptr)
        LSRRS->parent=node;
    node->right=LSRRS;
    if (RF!=nullptr) {
        if (RF->left == node) {
            RF->left=RRS;
        }
        else
            RF->right=RRS;
    }
    else {
        this->root=RRS;
    }
    //change Values:
    changeHeight(node);
    changeHeight(RRS);

}
template<class T>
void AVL<T>:: LR(Node<T> * node) {
    Node<T>* RLS = node->left;//ROOT LEFT SON

    RR(RLS);
    LL(node);
}
template<class T>
void AVL<T>::changeHeight(Node<T>* node) {
    if (node == nullptr)
        return;
    if (node->left!=nullptr && node->right!=nullptr) {
        node->hv = 1 + max(node->left->hv, node->right->hv);
        return;
    }
    if (node->left!=nullptr && node->right==nullptr) {
        node->hv =1+node->left->hv;
        return;
    }
    if (node->right==nullptr && node->left==nullptr) {
        node->hv = 0;
        return;
    }
    node->hv = 1 + node->right->hv;
}
//insert and remove part
template<class T>
bool AVL<T>::insert(const shared_ptr<T>&data) {
    if (this->root == nullptr && data!= nullptr) {
        this->root = new Node<T>(data);
        return true;
    }
    return insert_aux(this->root,data);
}
template<class T>
bool  AVL<T>::insert_aux(Node<T> *node,const shared_ptr<T>& data) {
    if (node==nullptr || data == nullptr || node->data== nullptr || *node->data==*data)
        return false;
    bool flag=true;
    if (*data>*node->data) {
        if (node->right)
            flag=insert_aux(node->right,data);
        else {
            connect(node,data,Right);
            flag = true;
        }
    }
    else {
        if (node->left)
            flag=insert_aux(node->left,data);
        else {
            connect(node,data,Left);
            flag = true;
        }
    }
    if(!flag){
        return false;
    }
    changeHeight(node);
    if (!Isbalance(node)){
        fixBalance(node);
    }
    return true;
}
template<class T>
void AVL<T>::connect(Node<T> *node,const shared_ptr<T> &data, const Key &key) {
    Node<T>* newNode = new Node<T>(data);
    newNode->parent=node;
    if (Left==key)
        node->left=newNode;
    else
        node->right=newNode;
}
template<class T>
bool AVL<T>::Isbalance(Node<T> *node) const {
    int balance=balanceF(node);
    if (balance>1||balance<-1)
        return false;
    return true;
}
template<class T>
void AVL<T>::fixBalance(Node<T> *node) {
    int Lb=balanceF(node->left);
    int Rb=balanceF(node->right);
    int balance=balanceF(node);
    if (balance==2 && Lb>=0)
        LL(node);
    if (balance==2 && Lb==-1)
        LR(node);
    if (balance==-2 && Rb<=0)
        RR(node);
    if (balance==-2 && Rb==1)
        RL(node);
    changeHeight(node);
}
template<class T>
int AVL<T>::balanceF(Node<T> * node)const {
    if (node==nullptr)
        return 0;
    int Rh=0;
    int Lh=0;
    if (node->right!=nullptr)
        Rh=node->right->hv+1;
    if (node->left!=nullptr)
        Lh=node->left->hv+1;
    return Lh-Rh;
}
//end insert


//find part:
template<class T>
Node<T>* AVL<T>::find(const T &data) const {
  return  find_aux(this->root,data);
}
template<class T>
Node<T>* AVL<T>::find_aux(Node<T> *node,const T& data)const{
    if (node==nullptr)
        return nullptr;
    if (*(node->data)==data)
        return node;
    if (data>*(node->data))
        return find_aux(node->right,data);
    return find_aux(node->left,data);
}
//end find part

//destructor part:
template<class T>
AVL<T>::~AVL() {
    if (root != nullptr)
        del(root);
}
template<class T>
void AVL<T>::del(Node<T> *node) {
    if (node == nullptr)
        return;
    if (node->left!=nullptr)
        del(node->left);
    if (node->right!=nullptr)
        del(node->right);
    //delete part:
    delete node;
    node = nullptr;
    deletedNodes++;
}

template<class T>
Node<T>* AVL<T>::findSuccessor(Node<T> *target) {
    if(!root || !target){
        return nullptr;
    }
    // Case 1: Right subtree exists — successor is leftmost node in right subtree
    if (target->right) {
        Node<T>* curr = target->right;
        while (curr->left)
            curr = curr->left;
        return curr;
    }
    // Case 2: No right subtree — go up to the first ancestor where target is in left subtree
    Node<T>* ancestor = target->parent;
    while (ancestor && ancestor->right == target) {
        target = ancestor;
        ancestor = ancestor->parent;
    }
    return ancestor;
}

template<class T>
Node<T>* AVL<T>::findNode(Node<T>* node, const T& data) {
    if(!node){
        return nullptr;
    }
    if(data == *node->data){
        return node;
    }
    else if(*(node->data) > data ){
        return findNode(node->left, data);
    }
    return findNode(node->right,data);
}

template<class T>
bool AVL<T>::removeNode(Node<T>* node) {
    if(!root || !node){
        return false;
    }
    if(node->left  && node->right){
        Node<T>* successor = findSuccessor(node);
        if(!successor || node == successor){
            return false;
        }
        std::swap(node->data,successor->data);
        node = successor;
    }
    Node<T>* child = (node->left) ? node->left : node->right;
    Node<T>* parent = node->parent;
    if (!parent) {
        root = child;
        if (child)
            child->parent = nullptr;
        delete node;
        node = nullptr;
        deletedNodes++;
        return true;
    }
    if (parent->left == node)
        parent->left = child;
    else
        parent->right = child;

    if (child)
        child->parent = parent;

    delete node;
    node = nullptr;
    ++deletedNodes;
    while (parent) {
        changeHeight(parent);
        int balance = balanceF(parent);
        if (balance > 1) {
            if (balanceF(parent->left) >= 0)
                LL(parent);
            else
                LR(parent);
        }
        else if(balance < -1){
            if (balanceF(parent->right) <= 0)
                RR(parent);
            else
                RL(parent);
        }
        parent = parent->parent;
    }
    return true;
}