#include<iostream>
using namespace std;

class Node{
    public:
        string keyword,meaning;
        Node *left,*right;

        Node(string k,string m){
            keyword = k;
            meaning = m;
            left = right = NULL;
        }
};

class DictionaryBST{
    private:
        Node* root;

        Node* insert(Node* root,string key,string meaning){
            if(root == NULL){
                return new Node(key,meaning);
            }
            if(key < root->keyword){
                root->left = insert(root->left,key,meaning);
            }
            else if(key > root->keyword){
                root->right = insert(root->right,key,meaning);
            }
            return root;
        }

        void inorder(Node* root){         
            if(root!=NULL){
                inorder(root->left);
                cout<<root->keyword<<":"<<root->meaning;
                inorder(root->right);
            }
        }

        void reverseinorder(Node* root){                
            if(root!=NULL){
                reverseinorder(root->right);
                cout<<root->keyword<<":"<<root->meaning;
                reverseinorder(root->left);
            }
        }

        Node* findMin(Node* root){
            while(root->left != NULL){
                root = root->left;
            }
            return root;
        }

        Node* deleteNode(Node* root,string key){
            if(root == NULL) return NULL;

            if(key < root->keyword){
                root->left = deleteNode(root->left,key);
            }
            else if(key > root->keyword){
                root->right = deleteNode(root->right,key);
            }
            else{
                if(root->left == NULL) return root->right;
                if(root->right == NULL) return root->left;

                Node* temp = findMin(root->right);
                root->keyword = temp->keyword;
                root->meaning = temp->meaning;
                root->right = deleteNode(root->right,temp->keyword);
            }
            return root;
        }
    public:
        DictionaryBST() {
             root = NULL;
        }

        void add(){
            string key,meaning;
            cout<<"\nEnter a number of key:\n";
            cin>>key;
            cout<<"\nEnter a number of Meaning:";
            cin.ignore();
            getline(cin,meaning);

            root = insert(root,key,meaning);
        }

        void displayAscending(){
            cout<<"\nDictionary in Ascending order\n";
            inorder(root);
        }

        void displayDescending(){
            cout<<"\nDictionary in Descending order\n";
            reverseinorder(root);
        }

        void deleteKey(){
            string key;
            cout<<"\nEnter a Keyword:\n";
            cin>>key;
            root = deleteNode(root,key);
        }

        void update(){
            string key, newMeaning;
            cout<<"Enter Keyword to update:";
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

        void searchComparisons(){
            int height = getHeight(root);
            cout<<"Maximum comparisons required:"<<height<<endl;
        }

        int getHeight(Node* root){
            if(root == NULL) return 0;

            int left = getHeight(root->left);
            int right = getHeight(root->right);
            return max(left,right) +1;
        }
};

int main(){
    DictionaryBST d;
    int choice;

    do{
        cout<<"\n1. Add()\n2. Delete\n3. Update\n4. Display Ascending\n5. Display Decending\n6. Max Comparisons\n7. Exit\n";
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

    }while(choice !=7);

    return 0;
}