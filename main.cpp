#include <iostream>
#include <string>
#include <fstream>
#include <iomanip> //  set the width or for setw
using namespace std;

int studentcount = 0;
int regNo[100];
string name[100];
string dept[100];
float gpa[100];

string courseCode[6];
string courseName[6];
int creditHours[6];
int coursecount = 0;

int marks[100][6];

int enrolled[100][6];


void saveStudents(){
  ofstream f("students.txt",ios::out);
  f<<studentcount<<endl;
  for (int i=0; i<studentcount; i++){
    f<<regNo[i]<<endl<<name[i]<<endl<<dept[i]<<endl;
  }
  f.close();
}

void loadStudents(){
  ifstream f("students.txt");
  if(!f){
    return;
  }
  f>>studentcount;
  f.ignore();
  for (int i =0; i<studentcount; i++){
    f>>regNo[i];
    f.ignore();
    getline(f,name[i]);
    getline(f,dept[i]);
  }
  f.close();
}

void saveCourses(){
  ofstream f("courses.txt",ios::out);
  f<<"Total Courses"<<endl;
  f<<coursecount<<endl;
  for(int i=0; i<coursecount; i++){
    f<<courseCode[i]<<endl<<courseName[i]<<endl<<creditHours[i]<<endl;
  }
  f.close();
}
void loadCourses(){
  ifstream f("courses.txt");
  if (!f){
    return;
  }
  string label;
  getline(f,label);
  f>>coursecount;
  for (int i=0; i<coursecount; i++){
    f>>courseCode[i];
    f.ignore();
    getline(f,courseName[i]);
    f>>creditHours[i];
  }
  f.close();
}

void saveMarks(){
  ofstream f("marks.txt");
  for (int i=0; i<studentcount; i++){
    for (int j=0; j<coursecount; j++){
      f<<marks[i][j]<<" ";
    }
    f<<endl;
}
  f.close();
}

void loadMarks(){
  ifstream f("marks.txt");
  if(!f){
    return;
  } 
  for(int i=0; i<studentcount; i++){
    for(int j=0; j<coursecount; j++){
      f>>marks[i][j];
    }
  }
  f.close();
}

void saveEnrollment(){
  ofstream f ("enrolled.txt");
  for(int i=0; i<studentcount; i++){
    for(int j=0; j<coursecount; j++){
      f<<enrolled[i][j]<<" ";
    }
    f<<endl;
  }
  f.close();
}

void loadEnrollment(){
  ifstream f ("enrolled.txt");
  if(!f){
    return;
  }
  for(int i=0; i<studentcount; i++){
    for(int j=0; j<coursecount; j++){
      f>>enrolled[i][j];
    }
  }
  f.close();
}

int findStudentRec(int r, int i){ //it checks one student and if its not a match it call it self
  if(i==studentcount){
    return -1;
  }
  if (regNo[i]==r){
    return i;
  }
  return findStudentRec(r,i+1);
}

int findStudent(int r){
  return findStudentRec(r,0); // 0 means start checking form the first Student

}
void registerStudent(){
  int r;
  string n;
  string d;
  cout<<"Enter Reg No of Student: ";
  cin>>r;
  if(findStudent(r)!=-1){
    cout<<"Student already registered."<<endl;
    return;
  }
  if(r<=0){
    cout<<"Invalid reg number. "<<endl;
    return;
  }
  cin.ignore();
  cout<<"Enter the Student Name: ";
  getline(cin,n);
  cout<<"Enter Department:";
  getline(cin,d);
  regNo[studentcount] = r;
  name[studentcount] = n;
  dept[studentcount] = d;
  gpa[studentcount] = 0;
  studentcount++;
  saveStudents();
  cout<<endl<<"Student registered successfully!"<<endl;
}

void viewStudents(){
  cout<<endl;
if(studentcount == 0){
  cout<<"No Students"<<endl;
}
else {
  cout<<left<<setw(10)<<"Reg No."<<left<<setw(18)<<"Name"<<left<<setw(20)<<"Department"<<"GPA"<<endl;
  for (int i=0; i<studentcount; i++){
    cout<<left<<setw(10)<<regNo[i]<<left<<setw(18)<<name[i]<<left<<setw(20)<<dept[i]<<fixed<<setprecision(2)<<gpa[i]<<endl;
  }
}
}


void addCourse(){
  string course;
  string cname;
  int chours;
  if(coursecount == 6){
    cout<<"Maximum 6 courses reached"<<endl;
    return;

  }
  cout<<"Enter Course code: ";
  cin>>course;
  cin.ignore();
  cout<<"Enter the Course Name: ";
  getline(cin,cname);
  cout<<"Enter Credit Hourse:";
  cin>>chours;
  courseCode[coursecount] = course;
  courseName[coursecount] = cname;
  creditHours[coursecount] = chours;
  coursecount++;
  saveCourses();
  cout<<endl<<"Course added successfully!"<<endl;

}

void viewCourses(){
   cout<<"\n------ Courses ------\n";
  if(coursecount == 0){
  cout<<"No Course Added yet"<<endl;
}
else {
  for (int i=0; i<coursecount; i++){
    cout<<i+1<<". "<<courseCode[i]<<" | "<<courseName[i]<<" | "<<creditHours[i]<<endl;
  }
}
}

float getGradePoint(int m){
  if (m >= 85) return 4.00;
  else if (m >= 80) return 3.67;
  else if (m >= 75) return 3.33;
  else if (m >= 70) return 3.00;
  else if (m >= 65) return 2.67;
  else if (m >= 61) return 2.33;
  else if (m >= 58) return 2.00;
  else if (m >= 55) return 1.67;
  else if (m >= 53) return 1.33;
  else if (m >= 50) return 1.00;
  else return 0;
}

float calculateGPA(int s){
float totalPoints = 0;
int totalCredits = 0;
for (int c=0; c<coursecount; c++){
  if (enrolled[s][c]==1){
  totalPoints = totalPoints+ getGradePoint(marks[s][c])*creditHours[c];
  totalCredits = totalCredits+creditHours[c];
}
}

if(totalCredits == 0){
  return 0;
}
else 
return totalPoints/totalCredits;
}

void enterMarks(){
  int r;
  cout<<"Enter Reg No: ";
  cin>>r;
  int s = findStudent(r);
  if(s==-1){
    cout<<"Student not found"<<endl;
    return;
  }
    viewCourses();
    int c;
    cout<<"Choose Course number: ";
    cin>>c;
    c = c-1;
    if(c<0 || c>= coursecount ){
      cout<<"Invalid course"<<endl;
      return;
    }
     if(enrolled[s][c]==0){
      cout<<"Student is not enrolled in this course"<<endl;
      return;
    }
    int m;
    cout<<"Enter marks (0-100): ";
    cin>>m;
    if(m<0 || m>100){
      cout<<"Marks must be 0-100"<<endl;
      return;
    }
   
    marks[s][c] = m;
    saveMarks();
    gpa[s] = calculateGPA(s);
    cout<<"Marks saved!"<<endl;  
}

void getHighLow(int s, int &high, int &low){
  high = marks[s][0];
  low = marks[s][0];
  for(int c=1; c<coursecount; c++){
    if (marks[s][c]>high){
      high = marks[s][c];
    }
    if(marks[s][c]<low){
      low=marks[s][c];
    }
  }
}

float averageMarks(int *row, int n){
  int sum = 0;
  for (int i=0; i<n; i++){
    sum = sum + *(row+i);
  }
  if(n==0){
    return 0;
  }
  else {
    return (float)sum/n;
  }
}

void viewMarks(){
  int r;
  cout<<"Enter Reg No: ";
  cin>>r;
  int s = findStudent(r);
  if (s == -1){
    cout<<"Student not found"<<endl;
    return;
  }
  cout<<endl<<"Marks of "<<name[s]<<":"<<endl;
  for(int c=0; c<coursecount; c++){
    cout<<courseCode[c]<<" : "<<marks[s][c]<<endl;
  }
  int h,l;
  getHighLow(s,h,l);
  cout<<endl;
  cout<<"Highest: " <<h<<endl;
  cout<<"Lowest: "<<l<<endl;
  cout<<"Average: "<<fixed<<setprecision(2)<<averageMarks(marks[s], coursecount);
  cout<<endl;
}


string getGrade(int m){
  if (m >= 85) return "A";
  else if (m >= 80) return "A-";
  else if (m >= 75) return "B+";
  else if (m >= 70) return "B";
  else if (m >= 65) return "B-";
  else if (m >= 61) return "C+";
  else if (m >= 58) return "C";
  else if (m >= 55) return "C-";
  else if (m >= 53) return "D+";
  else if (m >= 50) return "D";
  else return "F";
}



void viewGrade(){
  int r;
  cout<<"Enter Reg No: ";
  cin>>r;
  int s = findStudent(r);
  if (s == -1){
    cout<<"Student not found"<<endl;
    return;
  }
  cout<<endl<<"Grades of "<<name[s]<<":"<<endl;
  for(int c=0; c<coursecount; c++){
    cout<<courseCode[c]<<" : "<<marks[s][c]<<" : "<<getGrade(marks[s][c])<<endl;

  }
  cout<<endl;
}

void viewGPA(){
  int r;
  cout<<"Enter Reg No: ";
  cin>>r;
  int s = findStudent(r);
  if(s==-1){
     cout<<"Student not found."<<endl;
     return;
  }
  cout<<"GPA of "<<name[s]<<": "<<fixed<<setprecision(2)<<gpa[s]<<endl;
}


void enrollStudent(){
  int r;
  cout<<"Enter Reg No: ";
  cin>>r;
  int s = findStudent(r);
  if(s==-1){
    cout<<"Student not found"<<endl;
    return;
  }
    viewCourses();
    int c;
    cout<<"Choose Course number: ";
    cin>>c;
    c = c-1;
    if(c<0 || c>= coursecount ){
      cout<<"Invalid course"<<endl;
      return;
    }

    if(enrolled[s][c]==1){
      cout<<endl<<"Already enrolled"<<endl;
      return ;
    }
    else {
      enrolled[s][c]=1;
      saveEnrollment();
      cout<<endl<<"Enrolled Successfully!"<<endl;
    }
  
}


void adminMenu(){
  int ch;
  do {
  cout<<endl<<"----- Admin Menu -----"<<endl;
  cout<<"1. Register Student "<<endl;
  cout<<"2. Add Course"<<endl;
  cout<<"3. Course Enrollement"<<endl;
  cout<<"0. Back"<<endl;
  cout<<"Enter your choice: ";
  cin>>ch;

  if(cin.fail()){
  cin.clear();
  cin.ignore(100,'\n');
  ch = -1;
}

  switch (ch){
  case 1: registerStudent();
  break;
  case 2: addCourse();
  break;
  case 3: enrollStudent();
  break;
  case 0: cout<<endl<<"Going back"<<endl;
  break;
  default: cout<<endl<<"Invalid choice"<<endl;
  }
 }while (ch !=0);
}
void teacherMenu(){
  int ch;
  do{
  cout<<endl<<"----- Teacher Menu -----"<<endl;
  cout<<"1. Enter Marks "<<endl;
  cout<<"2. View Students"<<endl;
  cout<<"3. View Course"<<endl;
  cout<<"0. Back"<<endl;
  cout<<"Enter your choice: ";
  cin>>ch;

  if(cin.fail()){
  cin.clear();
  cin.ignore(100,'\n');
  ch = -1;
}

  switch(ch){
  case 1: enterMarks();
  break;
  case 2: viewStudents();
  break;
  case 3: viewCourses();
  break;
  case 0: cout<<endl<<"Back"<<endl;
  break;
  default: cout<<endl<<"Invalid choice"<<endl;
  }
  } while(ch!=0);
}

void studentMenu(){
  int ch;
  do{
  cout<<endl<<"----- Student Menu -----"<<endl;
  cout<<"1. View Marks"<<endl;
  cout<<"2. View Grades "<<endl;
  cout<<"3. View GPA"<<endl;
  cout<<"0. Back"<<endl;
  cout<<"Enter your choice: ";
  cin>>ch;

  if(cin.fail()){
  cin.clear();
  cin.ignore(100,'\n');
  ch = -1;
}
  switch(ch){
  case 1: viewMarks();
  break;
  case 2: viewGrade();
  break;
  case 3: viewGPA();
  break;
  case 0: cout<<endl<<"Back"<<endl;
  break;
  default: cout<<endl<<"Invalid choice"<<endl;
  }
} while (ch !=0);
}


int main(){
  loadStudents();
  loadCourses();
  loadMarks();
  loadEnrollment();

  for(int i = 0; i<studentcount; i++){
    gpa[i] = calculateGPA(i);
  }
 
 

  int choice;
 do{
  cout<<endl<<"====== GIKI LMS ======"<<endl;
  cout<<"1. Admin"<<endl;
  cout<<"2. Teacher"<<endl;
  cout<<"3. Student"<<endl;
  cout<<"0. Exit"<<endl;
  cout<<endl<<"Enter your Choice:";
  cin>>choice;
  
  if(cin.fail()){   // These groups line is control 
    cin.clear();    //to unrelated value is give  
    cin.ignore(100,'\n'); //like i give a instead of any integer.
    choice = -1;
  }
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