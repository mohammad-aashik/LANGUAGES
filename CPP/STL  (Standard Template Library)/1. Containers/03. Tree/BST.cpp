#include <iostream>
using namespace std;

class Node{
    public:
        int num;
        Node *parent;
        Node *left;
        Node *right;

    // Node (){
    //     num = -1;
    //     left = nullptr;
    //     right = nullptr;
    //     parent = nullptr;
    // }

    Node(int n){
        num = n;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
    }
};

class BinaryTree{
    public:
        Node *root;
        int size;

    BinaryTree(){
        root = nullptr;
        size = 0;
    }

    void insert(int num){
        Node *temp = new Node(num);
        Node *current = root;
        Node *prev = nullptr;

        while(current != nullptr){
            prev = current;
            if(num > current -> num){
                current = current -> right;
            }
            else if(num < current -> num){
                current = current -> left;
            }
            else if(num == current -> num){
                cout<<"Duplicate number not Allowed"<<endl;
                return;
            }
        }

        if(prev == nullptr){
            root = temp;
        }
        else if(num > prev -> num){
            prev -> right = temp;
            temp -> parent = prev;
        }
        else if(num < prev -> num){
            prev -> left = temp;
            temp -> parent = prev;
        }

        size++;
    }

    void Delete(int num){
        if(size == 0){
            cout<<"Tree is Empty"<<endl;
        }
        else{
            Node *current = root;
            while(current != nullptr && current -> num != num){
            
                if(num > current -> num){
                    current = current -> right;
                }
                else if(num < current -> num){
                    current = current -> left;
                }
            }

            if(current == nullptr){
                cout<<"Search number is not exist"<<endl;
                return;
            }
            
            // Case 1: Node has no children
            if(current -> left == nullptr && current -> right == nullptr){
                
                if (current == root) {
                    root = nullptr;
                }
                else if (current == current->parent->left) {
                    current->parent->left = nullptr;
                }
                else {
                    current->parent->right = nullptr;
                }
                delete current;
                size--;

            }
            // Case 2: Node has only a right child
            else if (current->left == nullptr) {

                Node *child = current->right;

                if (current == root) {
                    root = child;
                }
                else if (current == current->parent->left) {
                    current->parent->left = child;
                }
                else {
                    current->parent->right = child;
                }

                child->parent = current->parent;

                delete current;
                size--;
            }
            // Case 3: Node has only a left child
            else if (current->right == nullptr) {

                Node *child = current->left;

                if (current == root) {
                    root = child;
                }
                else if (current == current->parent->left) {
                    current->parent->left = child;
                }
                else {
                    current->parent->right = child;
                }

                child->parent = current->parent;

                delete current;
                size--;
            }
            // Case 4: Node has two children
            else {

                // Find the maximum node in the left subtree
                Node *maxNode = current->left;

                while (maxNode->right != nullptr) {
                    maxNode = maxNode->right;
                }

                // Copy predecessor value
                current->num = maxNode->num;

                // Replace predecessor with its left child
                Node *child = maxNode->left;

                if (maxNode == current->left) {
                    current->left = child;
                }
                else {
                    maxNode->parent->right = child;
                }

                if (child != nullptr) {
                    child->parent = maxNode->parent;
                }

                delete maxNode;
                size--;
            }
            
        }
    }
    void Pre_Order(Node *print_node){
        if(print_node == nullptr){
           return; 
        }
        cout<<print_node ->num <<" ";
        Pre_Order(print_node ->left);
        Pre_Order(print_node ->right);
    }

    void In_Order(Node *print_node){
        if(print_node == nullptr){
           return; 
        }
        Pre_Order(print_node ->left);
        cout<<print_node ->num <<" ";
        Pre_Order(print_node ->right);
    }

    void Post_Order(Node *print_node){
        if(print_node == nullptr){
           return; 
        }
        Pre_Order(print_node ->left);
        Pre_Order(print_node ->right);
        cout<<print_node ->num <<" ";
    }
};

int main(){

    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    cout << "BST Created Successfully!" << endl;

    cout << "Total Nodes: " << tree.size << endl;

    tree.Delete(30);

    cout << "After Deletion: " << endl;

    cout << "\nPre-order Traversal: ";
    tree.Pre_Order(tree.root);

    cout << "\nIn-order Traversal: ";
    tree.In_Order(tree.root);

    cout << "\nPost-order Traversal: ";
    tree.Post_Order(tree.root);

    cout << endl;
    cout << "Total Nodes: " << tree.size << endl;

    return 0;
}