#include <iostream>
using namespace std;
int main(){
  int choice;
  cout<<"====== GIKI LMS ======"<<endl;
  cout<<"1. Admin"<<endl;
  cout<<"2. Teacher"<<endl;
  cout<<"3. Student"<<endl;
  cout<<"0. Exit"<<endl;

  cout<<"Enter your Choice: ";
  cin>>choice;

  switch (choice){
    case 1:{
      cout<<"Admin Selected";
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
  return 0;
}