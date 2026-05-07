#include<iostream>
#include<ios>
#include<limits>                 
#include <cstring>          

#define MAX 20            
using namespace std;

// Node class instead of struct
class Node{
	public:
		Node *LC; // left child
		char data;
		Node *RC; // right child

		Node(){                                
			LC = RC = NULL;
		}
};

class Stack{
   Node *stk[MAX];
   int top;
   
   public:
	Stack(){
	   top=-1;
	}
   
   void push(Node * val){
		if(!isFull())                 
			stk[++top]=val;             
		else
			cout<<"\nStack Full!";
   }

	Node* pop(){
		if(!isEmpty())                
			return stk[top--];         
		else
			cout<<"\nStack Empty!";
		return NULL;
	}
	
    bool isFull(){
		return (top==MAX-1);               
	}
	
	bool isEmpty(){
		return (top==-1);                
	}
};

class ExpressionTree{
	private:
		char exp[20];                  
		Node* root;              
   
	public:
		ExpressionTree(){
			root=NULL;
		}
		
		void readPrefixExp(){
			cout<<"\nEnter Prefix expression::";             
			cin>>exp;
		}
		
		void printPrefixExp(){
			cout<<"\nThe Prefix expression is::"<<exp;             
		}
		
		bool isOperator(char token){                                                            
			return (token=='+' || token=='-' || token=='*' || token=='/' || token=='^');
		}
		
		bool isOperand(char token){                                                      
			return ((token>='a' &&  token<='z') || (token>='A' &&  token<='Z'));
		}
		
		void generateExpTree(){
			Stack S;                                  
			Node *p;
			
			for (int i=strlen(exp)-1;i>=0;i--){             
				p=new Node;                    
				p->data=exp[i];         

				if(isOperand(exp[i]))          
					S.push(p);            

				else if (isOperator(exp[i])){
					p->LC=S.pop();               
					p->RC=S.pop();
					S.push(p);	
				}
			}
			root=S.pop();                   
		}
		
		void displayET(Node *t){               
			if(t){                
				displayET(t->LC);          
				cout<<t->data<<" ";       
				displayET(t->RC);      
			}
		}
		
		Node* getRoot(){
			return root;
		}
		
		void nonRecursivePost(Node* root)
		{
			if (root == NULL)
				return;

			Stack stack1, stack2;
			stack1.push(root);
			Node* node;

			while (!stack1.isEmpty()) {
				stack1.pop();
				stack2.push(node);

				if (node->LC)
					stack1.push(node);
				if (node->RC)
					stack1.push(node	);
			}

			while (!stack2.isEmpty()) {
				node = stack2.pop();               
				cout << node->data << " ";              
			}	
		}
};

int main(){
	ExpressionTree e1;
  	int choice=0;
	
  	while(choice!=6)
  	{	
  		cout<<"\n*************Expression Tree***************";
  		cout<<"\n1. Read Expression";
  		cout<<"\n2. Print Expression";
  		cout<<"\n3. Build Tree ";
  		cout<<"\n4. Print Tree Inorder";
		cout<<"\n5. Print Tree Non Recurssive Postorder";
  		cout<<"\n6. Exit Application";
  		cout<<"\nEnter your choice::";
		cin>>choice;

  		switch (choice){
  			case 1:
				e1.readPrefixExp();
  			 	break;
  			case 2:
  			 	e1.printPrefixExp();
  			 	break;
  			case 3:
  			 	e1.generateExpTree();
  			 	break;
  			case 4:
  			 	e1.displayET(e1.getRoot());
  			 	break;
			case 5:
  			 	e1.nonRecursivePost(e1.getRoot());
  			 	break;
  			case 6:
				cout<<"\nThanks for using Application!";
  			 	break;
  			default :
  			    cout<<"\nWrong choice!!";
  		}
  	}
	
	return 0;
}