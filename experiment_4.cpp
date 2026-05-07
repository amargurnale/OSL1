#include<iostream>
using namespace std;

class Node{
    public:
        string keyword, meaning;
        Node *left, *right;
        int height;

        Node(string k,string m){
            keyword = k;
            meaning = m;
            left = right = NULL;
            height = 1;
        }
};

class DictionaryAVL{
    private:
        Node* root;

        int getHeight(Node* node){
            if(node == NULL) return 0;
            return node->height;
        }

        int getBalance(Node* node){
            if(node == NULL) return 0;
            return getHeight(node->left) - getHeight(node->right);
        }

        
        Node* leftRotate(Node* root){
            Node* newRoot = root->right;
            Node* temp = newRoot->left;

            newRoot->left = root;
            root->right = temp;

            root->height = 1 + max(getHeight(root->left), getHeight(root->right));
            newRoot->height = 1 + max(getHeight(newRoot->left), getHeight(newRoot->right));

            return newRoot;
        }

        
        Node* rightRotate(Node* root){
            Node* newRoot = root->left;
            Node* temp = newRoot->right;

            newRoot->right = root;
            root->left = temp;

            root->height = 1 + max(getHeight(root->left), getHeight(root->right));
            newRoot->height = 1 + max(getHeight(newRoot->left), getHeight(newRoot->right));

            return newRoot;
        }

        Node* insert(Node* node,string key,string meaning){
            if(node == NULL)
                return new Node(key,meaning);

            if(key < node->keyword)
                node->left = insert(node->left,key,meaning);
            else if(key > node->keyword)
                node->right = insert(node->right,key,meaning);
            else
                return node;

            node->height = 1 + max(getHeight(node->left), getHeight(node->right));

            int balance = getBalance(node);                      

            // LL
            if(balance > 1 && key < node->left->keyword)
                return rightRotate(node);

            // RR
            if(balance < -1 && key > node->right->keyword)
                return leftRotate(node);

            // LR
            if(balance > 1 && key > node->left->keyword){
                node->left = leftRotate(node->left);               
                return rightRotate(node);
            }

            // RL
            if(balance < -1 && key < node->right->keyword){
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }

            return node;
        }

        Node* findMin(Node* node){
            while(node->left != NULL)
                node = node->left;
            return node;
        }

        Node* deleteNode(Node* root,string key){
            if(root == NULL) return root;

            if(key < root->keyword)
                root->left = deleteNode(root->left,key);
            else if(key > root->keyword)
                root->right = deleteNode(root->right,key);
            else{
                if(root->left == NULL)
                    return root->right;                                  
                else if(root->right == NULL)
                    return root->left;

                Node* temp = findMin(root->right);                       
                root->keyword = temp->keyword;                 
                root->meaning = temp->meaning;
                root->right = deleteNode(root->right,temp->keyword);
            }

            root->height = 1 + max(getHeight(root->left), getHeight(root->right));

            int balance = getBalance(root);

            if(balance > 1 && getBalance(root->left) >= 0)
                return rightRotate(root);

            if(balance > 1 && getBalance(root->left) < 0){
                root->left = leftRotate(root->left);
                return rightRotate(root);
            }

            if(balance < -1 && getBalance(root->right) <= 0)
                return leftRotate(root);

            if(balance < -1 && getBalance(root->right) > 0){
                root->right = rightRotate(root->right);
                return leftRotate(root);
            }

            return root;
        }

        void inorder(Node* root){
            if(root != NULL){
                inorder(root->left);
                cout<<root->keyword<<":"<<root->meaning<<endl;
                inorder(root->right);
            }
        }

        void reverseinorder(Node* root){
            if(root != NULL){
                reverseinorder(root->right);
                cout<<root->keyword<<":"<<root->meaning<<endl;
                reverseinorder(root->left);
            }
        }

    public:
        DictionaryAVL(){
            root = NULL;
        }

        void add(){
            string key,meaning;
            cout<<"\nEnter keyword:\n";
            cin>>key;
            cout<<"Enter Meaning:";
            cin.ignore();
            getline(cin,meaning);

            root = insert(root,key,meaning);
        }

        void deleteKey(){
            string key;
            cout<<"\nEnter Keyword:\n";
            cin>>key;
            root = deleteNode(root,key);
        }

        void update(){
            string key,newMeaning;
            cout<<"Enter Keyword:";
            cin>>key;

            Node* temp = root;
            while(temp != NULL){
                if(key == temp->keyword){
                    cout<<"Enter new Meaning:";
                    cin.ignore();
                    getline(cin,newMeaning);
                    temp->meaning = newMeaning;
                    cout<<"Updated Successfully!\n";
                    return;
                }
                else if(key < temp->keyword)
                    temp = temp->left;
                else
                    temp = temp->right;
            }
            cout<<"Keyword not Found\n";
        }

        void displayAscending(){
            cout<<"\nAscending Order:\n";
            inorder(root);
        }

        void displayDescending(){
            cout<<"\nDescending Order:\n";
            reverseinorder(root);
        }

        void searchComparisons(){
            cout<<"Max comparisons (Height): "<<getHeight(root)<<endl;
        }
};

int main(){
    DictionaryAVL d;
    int choice;

    do{
        cout<<"\n1.Add\n2.Delete\n3.Update\n4.Ascending\n5.Descending\n6.Max Comparisons\n7.Exit\n";
        cout<<"Enter choice:";
        cin>>choice;

        switch(choice){
            case 1: d.add(); break;
            case 2: d.deleteKey(); break;
            case 3: d.update(); break;
            case 4: d.displayAscending(); break;
            case 5: d.displayDescending(); break;
            case 6: d.searchComparisons(); break;
        }

    }while(choice != 7);

    return 0;
}
