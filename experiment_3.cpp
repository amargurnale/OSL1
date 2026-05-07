#include<iostream>
#include<ios>
#include<limits>
#include <cstring>
#include<queue>   
#define MAX 20
using namespace std;

// Node structure as CLASS
class Node{
    public:
        int val;
        Node *next;
};

typedef Node NODE;

// Implementation class
class GraphLandmarks{
    private:
        int GAM[10][10];
        int n;                   
        int VISITED[10];        
        NODE HeaderGAL[10];     
        
        string Landmark[10]={"Admin","Canteen","Sports","Workshop"};
    
    public:
        GraphLandmarks(){
            for(int i=0;i<10;i++)
                for(int j=0;j<10;j++)
                    GAM[i][j]=0;

            for(int i=1;i<10;i++){
                VISITED[i]=0;
                HeaderGAL[i].val=i;         
                HeaderGAL[i].next=NULL;    
            }
        }
        
        void initGraph(){
            for(int i=0;i<10;i++)
                for(int j=0;j<10;j++)
                    GAM[i][j]=0;
        
            for(int i=1;i<10;i++){
                VISITED[i]=0;
                HeaderGAL[i].val=i;
                HeaderGAL[i].next=NULL;
            }
        }
    
        void createGraph(){
            bool flag = true;            
            int s,d;
            
            NODE *p,*cur;
            
            cout<<"\nEnter graph details here!\n";
            cout<<"\nHow many nodes are there in the graph::";
            cin>>n;

            while(flag){
                cout<<"\nEnter source node:";
                cin>>s;
                cout<<"\nEnter destination node:";
                cin>>d;

                GAM[s][d]=1;
                
                p=new NODE;              
                p->val=d;
                p->next=NULL;

                if(HeaderGAL[s].next == NULL)                
                    HeaderGAL[s].next=p;
                else{
                    cur=HeaderGAL[s].next;               
                    while(cur->next != NULL)       
                        cur=cur->next;
                    
                    cur->next=p;
                }

                cout<<"\nDo you want to add more edges Yes-1 / No-0?::";
                cin>>flag;
            }
        }
        
        void displayGAM(){
            cout<<"\nThe Graph as adjacency matrix\n\t";
            for(int i=1;i<=n;i++)
                cout<<Landmark[i-1]<<"\t";

            for(int i=1;i<=n;i++){
                cout<<"\n"<<Landmark[i-1]<<"    ";
                for(int j=1;j<=n;j++)
                    cout<<GAM[i][j]<<"    ";
            }
        }
        
        void displayGAL(){
            NODE *cur;
            cout<<"\nThe Graph as adjacency List\nHEADER\t";

            for(int i=1;i<=n;i++){
                cout<<"\n["<<Landmark[i-1]<<"|"<<HeaderGAL[i].next<<"]->";
                cur=HeaderGAL[i].next;

                while(cur){
                    cout<<"["<<Landmark[cur->val-1]<<"|"<<cur->next<<"]->";
                    cur=cur->next;
                }
                cout<<"NULL";
            }
        }
        
        void DFS(int v){
            if(!(v>=1 && v<=n))
                return;

            VISITED[v]=1;
            cout<<Landmark[v-1]<<"->";

            for (int w=1;w<=n;w++)
                if(GAM[v][w]==1 && VISITED[w]==0)
                    DFS(w);
        }
        
        void initVISITED(){
            for(int i=1;i<10;i++)
                VISITED[i]=0;
        }
        
        // ✅ BFS using STL queue
        void BFS(int v){
            queue<int> Qobj;   
            NODE *cur;

            if(!(v>=1 && v<=n))
                return;
            
            Qobj.push(v);
            VISITED[v]=1;
            
            while(!Qobj.empty()){
                v=Qobj.front();
                Qobj.pop();
                cout<<Landmark[v-1]<<"->";

                cur=HeaderGAL[v].next;

                while(cur){
                    if(VISITED[cur->val] == 0){
                        Qobj.push(cur->val);
                        VISITED[cur->val]=1;
                    }
                    cur=cur->next;
                }
            }
        }
};

int main(){
    GraphLandmarks G;
    int choice=0,s;

    while(choice != 6){
        cout<<"\n****************Graph Operations (DFS/BFS)**************";
        cout<<"\n1. Create Graph";
        cout<<"\n2. Display Graph as Adejececny Matrix";
        cout<<"\n3. Display Graph as Adejececny List";
        cout<<"\n4. Traveral Graph DFS";
        cout<<"\n5. Traveral Graph BFS";
        cout<<"\n6. Exit";
        cout<<"\nWhat operation you want::";
        cin>>choice;
        
        switch(choice){
            case 1:
                G.initGraph();
                G.createGraph();
                break;
            case 2:
                G.displayGAM();
                break;
            case 3:
                G.displayGAL();
                break;
            case 4:
                cout<<"\nWhat is starting vertex::";
                cin>>s;
                G.initVISITED();
                G.DFS(s);
                break;
            case 5:
                cout<<"\nWhat is starting vertex::";
                cin>>s;
                G.initVISITED();
                G.BFS(s);
                break;
            case 6:
                cout<<"\nThanks for using application!!";
                break;
            default:
                cout<<"\nWrong Choice!!";
        }
    }
    return 0;
}