//Code by Pratham Bagri
//AVL implementation using pointer based structure
#include<iostream>
#include<algorithm>
using namespace std;

class node{
    public :
    int key, height, bf;
    node *left{nullptr}, *right{nullptr}, *parent{nullptr};
    node(int k) : key(k), height(0), bf(0) {}
};

class AVL{
    node* root{nullptr};
    void updatenode(node* z);
    node* successor(node* x);
    void rightrotation(node* z);
    void leftrotation(node* z);
    //Right Rotation followed by Left Rotation
    void rl_rotation(node* z);
    //Left Rotation followed by Right Rotation
    void lr_rotation(node* z);
    void rebalance(node* z);
    int getNodeHeight(node* n) {
        if (n == nullptr)
            return -1;
        return n->height;
    }
    void postorder(node* x);
    void in_display(node* x);
    public :
    void display(){
        cout << "-------- Tree ---------\n";
        in_display(root); 
        cout << "-----------------------\n";
    }
    void deletion(int k);
    node* search(int k);
    void insert(int k);
    ~AVL(){
        postorder(root);
    }
};

void AVL :: updatenode(node* z){
    if(z!= nullptr){
        z->height = max(getNodeHeight(z->left), getNodeHeight(z->right))+1;
        z->bf = getNodeHeight(z->left) - getNodeHeight(z->right);
    }
}   

node* AVL :: successor(node *x){
    node* _successor{nullptr}, *y{nullptr};
    if(x->right != nullptr){
        y = x->right;
        while(y->left != nullptr){
            y=y->left;
        }
        return y;
    }
    while(x->parent != nullptr && x->parent->right == x ){
        x = x->parent;
    }
    return x->parent;
}

void AVL :: deletion(int k){
    node* to_be_deleted{search(k)};
    node* x{to_be_deleted}, *y{nullptr}, *z{nullptr}, *yparent{nullptr};
    if(x == nullptr)
        return;
    if(x->left == nullptr || x->right == nullptr)
        y = x;
    else
        y = successor(x);
    yparent=y->parent;
    if(y->left != nullptr)
        z = y->left;
    else
        z = y->right;
    if(z!= nullptr)
        z->parent = yparent;
    if(y->parent != nullptr)
        if(y->parent->key > y->key)
            y->parent->left = z;
        else
            y->parent->right = z;
    else root = z;
    if(x != y){
        x->key = y->key;
    }
    delete y;
    rebalance(yparent);
}

void AVL :: rebalance(node* newnode){
    node* temp{newnode};
    while(temp!= nullptr){
        updatenode(temp);
        if(temp->bf > 1){
            if(getNodeHeight(temp->left->left)>=getNodeHeight(temp->left->right))
                rightrotation(temp);
            else
                lr_rotation(temp);
        }
        else if(temp->bf < -1){
            if(getNodeHeight(temp->right->left)>getNodeHeight(temp->right->right))
                rl_rotation(temp);
            else
                leftrotation(temp);
        }
        temp = temp->parent;
    }
}


void AVL :: leftrotation(node* z){
    node *x = z;
    z = z->right;
    z->parent = x->parent;
    if(x->parent != nullptr)
        if(x->parent->left == x)
            x->parent->left = z;
        else
            x->parent->right = z;
    else
        root = z;
    x->parent = z;
    x->right = z->left;
    if(z->left != nullptr)
    z->left->parent = x;
    z->left = x;
    updatenode(x);
    updatenode(z);
}

void AVL :: rightrotation(node *z){
    node *x = z;
    z = z->left;
    z->parent = x->parent;
    if(x->parent != nullptr)
        if(x->parent->left == x)
            x->parent->left = z;
        else
            x->parent->right = z;
    else
        root = z;
    x->parent = z;
    x->left = z->right;
    if(z->right != nullptr)
    z->right->parent = x;
    z->right = x;
    updatenode(x);
    updatenode(z);
}

void AVL :: lr_rotation(node*z){
    node *x = z->left;
    leftrotation(x);
    rightrotation(z);
}

void AVL :: rl_rotation(node*z){
    node *x = z->right;
    rightrotation(x);
    leftrotation(z);
}

void AVL :: insert(int k){
    node* x{root}, *y;
    node* newnode= new node(k);
    if(root == nullptr){
        root = newnode;
        return;
    }
    while(x!=nullptr){
        y = x;
        if(x->key > k)
            x = x->left;
        else 
            x = x->right;
    }
    newnode->parent = y;
    if(k > y->key)
        y->right = newnode;
    else    
        y->left = newnode;
    rebalance(y);
}

node* AVL :: search(int k){
    if(root == nullptr)
        return nullptr;
    node* temp = root;
    while(temp != nullptr){
        if(temp->key == k)
            return temp;
        else if(temp->key > k)
            temp = temp->left;
        else
            temp = temp->right;
    }
    return nullptr;
}

void AVL :: in_display(node* x){
    if(x==nullptr)
        return;
    if(x->left != nullptr)
        in_display(x->left);
    cout<<x->key<<"\n";
    if(x->right != nullptr)
        in_display(x->right);
}

void AVL :: postorder(node* x){
    if(x==nullptr)
        return;
    if(x->left != nullptr)
        postorder(x->left);
    if(x->right != nullptr)
        postorder(x->right);
    delete x;
}