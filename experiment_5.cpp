#include<iostream>
#include<ios>
#include<limits>               
#include<cstring>
#include<fstream>             
#include<iomanip>               
#define MAX 20
using namespace std;


class Student{
    public:
        int rollNo;
        string name;
        string division;
        string address;
};

typedef Student STU;



class SequentialFile
{
    private:
        STU obj;
        
    public:
        void readData();
        void printData();
        void insertRecord();
        void displayRecords();
        void deleteRecord(int);
        void updateRecord(int);
        void searchRecord(int);
};

void SequentialFile::readData(){
    cout<<"\nEnter Roll Number:";
    cin>>obj.rollNo;
    
    cout<<"\nEnter Student Name:";
    cin>>obj.name;
    
    cout<<"\nEnter Division:";
    cin>>obj.division;
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout<<"\nEnter Address:";
    getline(cin,obj.address);                  
}

void SequentialFile::printData(){
    cout<<"\nRoll No:"<<obj.rollNo;
    cout<<"\nName:"<<obj.name;
    cout<<"\nDivision:"<<obj.division;
    cout<<"\nAddress:"<<obj.address;
}

void SequentialFile::insertRecord(){
    fstream out;
        
    out.open("student.txt",ios::app|ios::binary);
    readData();
    out.write((char*)&obj,sizeof(obj));
    out.close();
}

void SequentialFile::displayRecords(){
    fstream in;
    in.open("student.txt",ios::in|ios::binary);
    
    while(in.read((char*)&obj,sizeof(obj))){
        cout<<"\n"<<obj.rollNo<<setw(15)<<obj.name<<setw(15)<<obj.division<<setw(20)<<obj.address;
    }
    
    cout<<"\n";
    in.close();
}

void SequentialFile::searchRecord(int roll){
    fstream in;
    in.open("student.txt",ios::in|ios::binary);
    
    while(in.read((char*)&obj,sizeof(obj))){
        if(obj.rollNo==roll){
            cout<<"\nRecord Found";
            cout<<"\n"<<obj.rollNo<<setw(15)<<obj.name<<setw(15)<<obj.division<<setw(20)<<obj.address;
            return;
        }
    }
    cout<<"\nRecord not found";
    in.close();
}    

void SequentialFile::updateRecord(int roll){
    fstream inout;
    int count=0;
    inout.open("student.txt",ios::in| ios::out|ios::binary);
    
    while(inout.read((char*)&obj,sizeof(obj))){
        count++;
        if(obj.rollNo==roll){
            cout<<"\nRecord Found";
            cout<<"\n"<<obj.rollNo<<setw(15)<<obj.name<<setw(15)<<obj.division<<setw(20)<<obj.address;
            
            readData();
            inout.seekp(sizeof(obj)*(count-1),ios::beg);
            inout.write((char*)&obj,sizeof(obj));
            return;
        }
    }
    cout<<"\nRecord not found";
    inout.close();
}

void SequentialFile::deleteRecord(int roll){
    fstream in;
    in.open("student.txt",ios::in|ios::binary);
    
    fstream out;
    out.open("temp.txt",ios::out|ios::binary);
    
    while(in.read((char*)&obj,sizeof(obj))){
        if(obj.rollNo != roll){
            out.write((char*)&obj,sizeof(obj));
        }
    }
    in.close();
    out.close();
    
    remove("Student.txt");
    rename("temp.txt","student.txt");
}

int main(){
    SequentialFile t1;
    int roll;
    int ch=0;
    
    while(ch!=6)
    {
        cout<<"\n*******  SEQUENTIAL FILE PROGRAM (STUDENT) ********** \n\n";
        cout<<"\n1.INSERT RECORD\n2.DISPLAY ALL RECORD\n3.SEARCH RECORD\n4.UPDATE RECORD\n5.DELETE RECORD\n6.EXIT";
        cout<<"\nEnter your choice:";
        cin >> ch;
        
        switch(ch)
        {
        case 1:
            t1.insertRecord();
            cout<<"\n\nRecord Inserted..\n\n";
            break;
            
        case 2:
            t1.displayRecords();
            break;
            
        case 3:
            cout<<"\nEnter Roll No to search:";
            cin>>roll;
            t1.searchRecord(roll);
            break;
            
        case 4:
            cout<<"\nEnter Roll No to update:";
            cin>>roll;
            t1.updateRecord(roll);
            break;
            
        case 5:
            cout<<"\nEnter Roll No to delete:";
            cin>>roll;
            t1.deleteRecord(roll);
            break;
            
        case 6:
            exit(0);
        }
    }
    return 0;
}