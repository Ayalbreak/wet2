#pragma once
#include <memory>
#include <bits/streambuf_iterator.h>
using namespace std;
static int deletedNodes=0;
enum  Key {Left, Right
};
template<class T>
struct NodeTree {
   shared_ptr<T> data;
    int hv;
    int size;
    NodeTree* parent;
    NodeTree * left;
    NodeTree * right;
    explicit NodeTree(const shared_ptr<T>& data):data(data),hv(0),size(1),parent(nullptr),left(nullptr),right(nullptr){}
    ~NodeTree()=default;
};
template<class T>
class AVL {
    void changeHeight(NodeTree<T>* node);
    bool insert_aux(NodeTree<T>* node,const shared_ptr<T>& data);
    void connect(NodeTree<T>* node,const shared_ptr<T>& data,const Key & key);
    bool Isbalance(NodeTree<T>* node) const;
    void fixBalance(NodeTree<T>* node);
    int balanceF(NodeTree<T>* node) const;
    NodeTree<T>* find_aux(NodeTree<T>* node,const T& data)const;
    NodeTree<T>* findNode(NodeTree<T>* node, const T& data);
    void del(NodeTree<T>* node);
    NodeTree<T>* findSuccessor(NodeTree<T>* target);
    int findRank_aux(const T& data,NodeTree<T> * root,int rank)const ;
    NodeTree<T> * getDatabyRank_aux(NodeTree<T> * root,int rank)const;
public:
    NodeTree<T> * root;
    AVL():root(nullptr){}
    void LL(NodeTree<T>* node);
    void RL(NodeTree<T>* node);
    void RR(NodeTree<T>* node);
    void LR(NodeTree<T>* node);
    bool insert(const shared_ptr<T>& data);
    NodeTree<T>* find(const T& data)const;
    bool removeNode(NodeTree<T>* node);
    int inorder(NodeTree<T>* node,int& index, shared_ptr<T>* array, int maxSize);
    void set_new_root(NodeTree<T>* new_root);
    int findRank(const T& data) const ;
     NodeTree<T> * getDatabyRank(int rank);
    ~AVL();
};
//getRank and FindRank
template<class T>
NodeTree<T> *AVL<T>::getDatabyRank(int rank) {
    return getDatabyRank_aux(root,rank);
}
template<class T>
NodeTree<T> *AVL<T>::getDatabyRank_aux(NodeTree<T> * root,int rank) const {
    if (root == nullptr)
        return nullptr;
    int sons=1;
    if (root->left != nullptr)
        sons+=root->left->size;
    if (rank+1 ==sons)
        return root;
    if (rank+1 > sons)
        return getDatabyRank_aux(root->right,rank-sons);
    else
        return getDatabyRank_aux(root->left,rank);
}

template<class T>
int AVL<T>::findRank(const T& data) const  {
    return findRank_aux(data,root,0);
}
template<class T>
int AVL<T>::findRank_aux(const T & data,NodeTree<T> *root,int rank) const {
    if (!root) return -1;
    if (data== *(root->data)) {
        if (root->left==nullptr)
            return rank;
        return rank+root->left->size;
    }
    if (data>*(root->data)){
        if (root->left==nullptr)
            return findRank_aux(data,root->right,rank+1);
        return findRank_aux(data,root->right,rank+1+root->left->size);
    }
        return findRank_aux(data,root->left,rank);
}
//Rotation part
template<class T>
void AVL<T>:: LL(NodeTree<T> * node) {
    NodeTree<T>* cR = node;//current Root
    NodeTree<T>* RLS=node->left;//ROOT LEFT SON
    NodeTree<T>* RF=node->parent;//ROOT FATHER
    NodeTree<T>* RSRLS=RLS->right;//RIGHT SON ROOT LEFT SON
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
void AVL<T>::RL(NodeTree<T> * node) {
    //setup vars
    NodeTree <T>* LRRS=node->right->left;//left ROOT RIGHT SON
    NodeTree <T>* RF=node->parent;//ROOT FATHER
    NodeTree <T>* LLRRS=LRRS->left;//left left ROOT RIGHT SON
    NodeTree <T>* RLRRS=LRRS->right;//right left ROOT RIGHT SON
    NodeTree <T>* RRS=node->right;//right node son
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
void AVL<T>:: RR(NodeTree<T> * node) {
    NodeTree<T>* RRS=node->right;//ROOT RIGHT SON
    NodeTree<T>* RF=node->parent;//ROOT FATHER
    NodeTree<T>* LSRRS= nullptr;//LEFT SON ROOT RIGHT SON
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
void AVL<T>:: LR(NodeTree<T> * node) {
    NodeTree<T>* RLS = node->left;//ROOT LEFT SON

    RR(RLS);
    LL(node);
}
template<class T>
void AVL<T>::changeHeight(NodeTree<T>* node) {
    if (node == nullptr)
        return;
    if (node->left!=nullptr && node->right!=nullptr) {
        node->hv = 1 + max(node->left->hv, node->right->hv);
        node->size=node->left->size+node->right->size+1;
        return;
    }
    if (node->left!=nullptr && node->right==nullptr) {
        node->hv =1+node->left->hv;
        node->size=node->left->size+1;
        return;
    }
    if (node->right==nullptr && node->left==nullptr) {
        node->hv = 0;
        node->size=1;
        return;
    }
    node->hv = 1 + node->right->hv;
    node->size=1+node->right->size;
}
//insert and remove part
template<class T>
bool AVL<T>::insert(const shared_ptr<T>&data) {
    if (this->root == nullptr && data!= nullptr) {
        this->root = new NodeTree<T>(data);
        return true;
    }
    return insert_aux(this->root,data);
}
template<class T>
bool  AVL<T>::insert_aux(NodeTree<T> *node,const shared_ptr<T>& data) {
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
void AVL<T>::connect(NodeTree<T> *node,const shared_ptr<T> &data, const Key &key) {
    NodeTree<T>* newNode = new NodeTree<T>(data);
    newNode->parent=node;
    if (Left==key)
        node->left=newNode;
    else
        node->right=newNode;
}
template<class T>
bool AVL<T>::Isbalance(NodeTree<T> *node) const {
    int balance=balanceF(node);
    if (balance>1||balance<-1)
        return false;
    return true;
}
template<class T>
void AVL<T>::fixBalance(NodeTree<T> *node) {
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
int AVL<T>::balanceF(NodeTree<T> * node)const {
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
NodeTree<T>* AVL<T>::find(const T &data) const {
  return  find_aux(this->root,data);
}
template<class T>
NodeTree<T>* AVL<T>::find_aux(NodeTree<T> *node,const T& data)const{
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
void AVL<T>::del(NodeTree<T> *node) {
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
NodeTree<T>* AVL<T>::findSuccessor(NodeTree<T> *target) {
    if(!root || !target){
        return nullptr;
    }
    // Case 1: Right subtree exists — successor is leftmost node in right subtree
    if (target->right) {
        NodeTree<T>* curr = target->right;
        while (curr->left)
            curr = curr->left;
        return curr;
    }
    // Case 2: No right subtree — go up to the first ancestor where target is in left subtree
    NodeTree<T>* ancestor = target->parent;
    while (ancestor && ancestor->right == target) {
        target = ancestor;
        ancestor = ancestor->parent;
    }
    return ancestor;
}

template<class T>
NodeTree<T>* AVL<T>::findNode(NodeTree<T>* node, const T& data) {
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
bool AVL<T>::removeNode(NodeTree<T>* node) {
    if(!root || !node){
        return false;
    }
    if(node->left  && node->right){
        NodeTree<T>* successor = findSuccessor(node);
        if(!successor || node == successor){
            return false;
        }
        std::swap(node->data,successor->data);
        node = successor;
    }
    NodeTree<T>* child = (node->left) ? node->left : node->right;
    NodeTree<T>* parent = node->parent;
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