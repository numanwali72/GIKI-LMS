#include <iostream>
using namespace std;
void adminMenu(){
  int ch;
  do {
  cout<<endl<<"----- Admin Menu -----"<<endl;
  cout<<"1. Register Student "<<endl;
  cout<<"2. Add Course"<<endl;
  cout<<"0. Back"<<endl;
  cout<<"Enter your choice: ";
  cin>>ch;
  switch (ch){
  case 1: cout<<"Register Student selected";
  break;
  case 2: cout<<"Add Course selected";
  break;
  case 0: cout<<"Going back";
  break;
  default: cout<<"Invalid choice";
  }

 }while (ch !=0);
}
void teacherMenu(){
  cout<<endl<<"----- Teacher Menu -----"<<endl;
  cout<<"1. Enter Marks "<<endl;
  cout<<"2. View Students"<<endl;
  cout<<"0. Back"<<endl;
}
void studentMenu(){
  cout<<endl<<"----- Student Menu -----"<<endl;
  cout<<"1. View Grades "<<endl;
  cout<<"2. View GPA"<<endl;
  cout<<"0. Back"<<endl;
}
int main(){
   int choice;
 do{
  cout<<endl<<"====== GIKI LMS ======"<<endl;
  cout<<"1. Admin"<<endl;
  cout<<"2. Teacher"<<endl;
  cout<<"3. Student"<<endl;
  cout<<"0. Exit"<<endl;
  cout<<endl<<"Enter your Choice:";
  cin>>choice;
  switch (choice){
    case 1:{
      adminMenu();
    }
    break;
    case 2:{
      teacherMenu();
    }
    break;
    
    case 3:{
      studentMenu();
    }
    break;
    case 0:{
      cout<<"Good Bye";
    }
    break;
    default:
    cout<<"Invalid Choice";
  }
  cout<<endl;
} while (choice !=0);
  return 0;
}