#pragma once
#include "Hunter.h"
#include <memory>
using namespace std;
template<class T>
struct Node{
    shared_ptr<T> data;
    Node * next;
    explicit Node(shared_ptr<T> data):data(data),next(nullptr){}
};
template<class T>
class Chain {
    Node<T>* head;
public:
    Chain():head(nullptr){}
    ~Chain(){
        while (head != nullptr){
            Node<T>* temp = head->next;
            delete head;
            head = temp;
        }
    }
    void add(shared_ptr<T> data) {
        Node<T>* newNode = new Node<T>(data);
        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node<T>* temp = head;
            head = newNode;
            newNode->next = temp;
        }
    }
    Node<T>* search(const int  &data) {
        Node<T>* temp = head;
        while (temp != nullptr) {
            if (*(temp->data) == data) {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    Node<T>* getHead() {
        return head;
    }
    void setHead(Node<T>* head) {
        this->head = head;
    }
};


class Dynamic_array {
    Chain<Hunter> * arr;
    int k;
    int n;
    int hash(int id) const ;
    bool convert();
    public:
    Dynamic_array() : arr(nullptr), k(100), n(0) {
        arr = new Chain<Hunter>[k];
    }
    ~Dynamic_array() {
        delete[] arr;
    }
    shared_ptr<Hunter> search(const Hunter  &data);
    bool insert(const shared_ptr<Hunter> &data);

    Dynamic_array(const Dynamic_array&) = delete;
    Dynamic_array& operator=(const Dynamic_array&) = delete;
};

