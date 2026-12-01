#include <iostream>
using namespace std;
void adminMenu(){
  cout<<endl<<"----- Admin Menu -----"<<endl;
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
      cout<<"Teacher Selected";
    }
    break;
    
    case 3:{
      cout<<"Student Selected";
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