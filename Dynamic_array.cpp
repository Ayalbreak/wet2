#include "Dynamic_array.h"
shared_ptr<Hunter> Dynamic_array::search(const Hunter &data) {
    Node<Hunter>* temp = arr[hash(data.getHunterId())].search(data.getHunterId());
    if (temp == nullptr) {
        return nullptr;
    }
    return temp->data;
}
bool Dynamic_array::insert(const shared_ptr<Hunter> &data) {//false לא הוספנו
    if (arr[hash(data->getHunterId())].search(data->getHunterId()) != nullptr) {
        return false;
    }
    try {
        arr[hash(data->getHunterId())].add(data);
        n++;
    }
    catch (...) {
        return false;
    }
    convert();
    return true;
}

int Dynamic_array::hash( int id)const {
    while (id<0)
        id+=100;
    return id % k;
}
bool Dynamic_array::convert() {//true if the convert succed or no need, else false
    if (n<k &&  n>k/4)
        return true;
    int oldK=k;
    if (n>=k)
        k=k*2;
    else
        k=k/2;
    if (k<100)
        k=100;
    Chain<Hunter>* tempArr;
    try {
        tempArr = new Chain<Hunter>[k];
    }
    catch (...) {
        k=oldK;
        return false;
    }
    try {
        for (int i=0; i<oldK; i++) {
            Node<Hunter> * temp = arr[i].getHead();
            while (temp != nullptr) {
                tempArr[hash(temp->data->getHunterId())].add(temp->data);
                temp = temp->next;
            }
        }
    }
    catch (...) {
        delete[] tempArr;
        k=oldK;
        return false;
    }
    delete [] arr;
    arr=tempArr;
    return true;
}