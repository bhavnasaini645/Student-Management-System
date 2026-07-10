#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
using namespace std;

struct Student{int id; string name; int age; string course;};

void addStudent(){
    Student s; ofstream file("students.txt",ios::app);
    if(!file){cout<<"File error\n"; return;}
    cout<<"ID: ";cin>>s.id; cin.ignore();
    cout<<"Name: "; getline(cin,s.name);
    cout<<"Age: "; cin>>s.age; cin.ignore();
    cout<<"Course: "; getline(cin,s.course);
    file<<s.id<<"\n"<<s.name<<"\n"<<s.age<<"\n"<<s.course<<"\n";
    cout<<"Student Added Successfully!\n";
}
void displayStudents(){
    Student s; ifstream file("students.txt");
    if(!file){cout<<"No records.\n"; return;}
    while(file>>s.id){
        file.ignore(); getline(file,s.name);
        file>>s.age; file.ignore();
        getline(file,s.course);
        cout<<"\nID: "<<s.id<<"\nName: "<<s.name<<"\nAge: "<<s.age<<"\nCourse: "<<s.course<<"\n----------------\n";
    }
}
void searchStudent(){
    Student s; int id; bool found=false;
    cout<<"Enter ID: "; cin>>id;
    ifstream file("students.txt");
    while(file>>s.id){
        file.ignore(); getline(file,s.name);
        file>>s.age; file.ignore();
        getline(file,s.course);
        if(s.id==id){
            cout<<"Found\nID:"<<s.id<<"\nName:"<<s.name<<"\nAge:"<<s.age<<"\nCourse:"<<s.course<<"\n";
            found=true; break;
        }
    }
    if(!found) cout<<"Student Not Found\n";
}
void updateStudent(){
    Student s; int id; bool found=false;
    cout<<"Enter ID: "; cin>>id;
    ifstream file("students.txt");
    ofstream temp("temp.txt");
    while(file>>s.id){
        file.ignore(); getline(file,s.name);
        file>>s.age; file.ignore();
        getline(file,s.course);
        if(s.id==id){
            found=true;
            cout<<"New Name: "; getline(cin>>ws,s.name);
            cout<<"New Age: "; cin>>s.age;
            cout<<"New Course: "; getline(cin>>ws,s.course);
        }
        temp<<s.id<<"\n"<<s.name<<"\n"<<s.age<<"\n"<<s.course<<"\n";
    }
    file.close(); temp.close();
    remove("students.txt"); rename("temp.txt","students.txt");
    cout<<(found?"Updated\n":"Not Found\n");
}
void deleteStudent(){
    Student s; int id; bool found=false;
    cout<<"Enter ID: "; cin>>id;
    ifstream file("students.txt");
    ofstream temp("temp.txt");
    while(file>>s.id){
        file.ignore(); getline(file,s.name);
        file>>s.age; file.ignore();
        getline(file,s.course);
        if(s.id==id){found=true; continue;}
        temp<<s.id<<"\n"<<s.name<<"\n"<<s.age<<"\n"<<s.course<<"\n";
    }
    file.close(); temp.close();
    remove("students.txt"); rename("temp.txt","students.txt");
    cout<<(found?"Deleted\n":"Not Found\n");
}
int main(){
    int ch;
    do{
        cout<<"\n1.Add\n2.Display\n3.Search\n4.Update\n5.Delete\n6.Exit\nChoice: ";
        cin>>ch;
        switch(ch){
            case 1:addStudent();break;
            case 2:displayStudents();break;
            case 3:searchStudent();break;
            case 4:updateStudent();break;
            case 5:deleteStudent();break;
            case 6:cout<<"Thank you\n";break;
            default:cout<<"Invalid\n";
        }
    }while(ch!=6);
    return 0;
}
