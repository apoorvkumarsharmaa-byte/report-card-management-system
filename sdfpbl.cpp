#include<iostream>
#include<string>
#include<iomanip>
#include<stdexcept>
using namespace std;

template<typename T>
T getMax(T a,T b){return(a>b)?a:b;}

void line(char c='-',int n=60){for(int i=0;i<n;i++)cout<<c;cout<<"\n";}
void box(string s,char c='=',int w=60){
    line(c,w);
    int pad=(w-s.size()-2)/2;
    cout<<c<<string(pad,' ')<<s<<string(w-pad-s.size()-2,' ')<<c<<"\n";
    line(c,w);
}
void center(string s,int w=60){
    int pad=(w-s.size())/2;
    cout<<string(pad,' ')<<s<<"\n";
}

class Person{
protected:
    string name,dob,fatherName,motherName,phone;
public:
    virtual void enter(){
        cout<<"  Enter Name         : ";getline(cin>>ws,name);
        cout<<"  Enter DOB          : ";cin>>dob;
        cout<<"  Enter Father Name  : ";getline(cin>>ws,fatherName);
        cout<<"  Enter Mother Name  : ";getline(cin>>ws,motherName);
        cout<<"  Enter Phone        : ";cin>>phone;
    }
    virtual void display(){
        cout<<"  | Name       : "<<left<<setw(42)<<name<<"|\n";
        cout<<"  | DOB        : "<<left<<setw(42)<<dob<<"|\n";
        cout<<"  | Father     : "<<left<<setw(42)<<fatherName<<"|\n";
        cout<<"  | Mother     : "<<left<<setw(42)<<motherName<<"|\n";
        cout<<"  | Phone      : "<<left<<setw(42)<<phone<<"|\n";
    }
    virtual ~Person(){}
};

class studentAttributes:public Person{
    int rollNo,classNo,secCode;
    float marks[5];
    float attendance,percentage;
    string grade;
    string subjects[5]={"Mathematics","Science","English","Hindi","Soc. Studies"};

    float calcPercentage(){
        float sum=0;
        for(int i=0;i<5;i++)sum+=marks[i];
        return sum/5.0;
    }
    string calcGrade(float p){
        if(p>=90)return"A+";
        if(p>=75)return"A";
        if(p>=60)return"B";
        if(p>=45)return"C";
        return"F";
    }
public:
    int getRoll(){return rollNo;}
    int getClass(){return classNo;}
    int getSecCode(){return secCode;}
    float getPercentage(){return percentage;}
    string getName(){return name;}

    void enter()override{
        Person::enter();
        cout<<"  Enter Roll No      : ";cin>>rollNo;
        cout<<"  Enter Class        : ";cin>>classNo;
        cout<<"  Enter Security Code: ";cin>>secCode;
        cout<<"  Enter Attendance % : ";cin>>attendance;
        cout<<"\n";
        line('-');
        center("ENTER MARKS (out of 100)");
        line('-');
        for(int i=0;i<5;i++){
            cout<<"  "<<left<<setw(16)<<subjects[i]<<": ";
            cin>>marks[i];
            if(marks[i]<0||marks[i]>100)throw invalid_argument("Marks must be between 0 and 100!");
        }
        percentage=calcPercentage();
        grade=calcGrade(percentage);
    }

    void display()override{
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        Person::display();
        cout<<"  | Roll No    : "<<left<<setw(42)<<rollNo<<"|\n";
        cout<<"  | Class      : "<<left<<setw(42)<<classNo<<"|\n";
        cout<<"  | Attendance : "<<left<<setw(41)<<(to_string((int)attendance)+"%")<<"|\n";
        cout<<"  | Percentage : "<<left<<setw(41)<<(to_string(percentage).substr(0,5)+"%")<<"|\n";
        cout<<"  | Grade      : "<<left<<setw(42)<<grade<<"|\n";
        cout<<"  +-"<<string(56,'-')<<"-+\n";
    }

    void displayReport(){
        cout<<"\n";
        box("  STUDENT REPORT CARD  ",'*');
        cout<<"\n";
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        center("PERSONAL INFORMATION");
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        Person::display();
        cout<<"  | Roll No    : "<<left<<setw(42)<<rollNo<<"|\n";
        cout<<"  | Class      : "<<left<<setw(42)<<classNo<<"|\n";
        cout<<"  | Attendance : "<<left<<setw(41)<<(to_string((int)attendance)+"%")<<"|\n";
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        cout<<"\n";
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        center("SUBJECT-WISE MARKS");
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        for(int i=0;i<5;i++){
            int filled=(int)(marks[i]/10);
            string bar="[";
            for(int j=0;j<10;j++)bar+=(j<filled)?"#":" ";
            bar+="]";
            cout<<"  | "<<left<<setw(14)<<subjects[i]<<" "<<bar<<"  "<<right<<setw(3)<<(int)marks[i]<<" /100        |\n";
        }
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        cout<<"\n";
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        cout<<"  |"<<string(58,' ')<<"|\n";
        string pctStr=to_string(percentage).substr(0,5)+"%";
        cout<<"  |   FINAL PERCENTAGE : "<<left<<setw(36)<<pctStr<<"|\n";
        cout<<"  |   FINAL GRADE      : "<<left<<setw(36)<<grade<<"|\n";
        cout<<"  |"<<string(58,' ')<<"|\n";
        cout<<"  +-"<<string(56,'-')<<"-+\n";
        cout<<"\n";
        if(grade=="F")      center("*** RESULT : FAIL - Please work harder! ***");
        else if(grade=="C") center("*** RESULT : PASS - Keep improving!      ***");
        else if(grade=="B") center("*** RESULT : PASS - Good performance!    ***");
        else if(grade=="A") center("*** RESULT : PASS - Excellent work!      ***");
        else                center("*** RESULT : PASS - Outstanding! TOPPER! ***");
        cout<<"\n";
    }
};

studentAttributes students[50];
int count=0;

void stats(){
    cout<<"\n";
    box("CLASS STATISTICS",'=');
    if(count==0){cout<<"  No student records found.\n\n";return;}
    float sum=0,mx=0,mn=100;
    int pass=0;
    for(int i=0;i<count;i++){
        float p=students[i].getPercentage();
        sum+=p;
        mx=getMax(mx,p);
        if(p<mn)mn=p;
        if(p>=45)pass++;
    }
    cout<<"  +-----------------------------+----------+\n";
    cout<<"  | Total Students              | "<<left<<setw(8)<<count<<" |\n";
    cout<<"  | Class Average               | "<<left<<setw(7)<<(to_string(sum/count).substr(0,5)+"%")<<" |\n";
    cout<<"  | Highest Percentage          | "<<left<<setw(7)<<(to_string(mx).substr(0,5)+"%")<<" |\n";
    cout<<"  | Lowest Percentage           | "<<left<<setw(7)<<(to_string(mn).substr(0,5)+"%")<<" |\n";
    cout<<"  | Students Passed             | "<<left<<setw(8)<<pass<<" |\n";
    cout<<"  | Students Failed             | "<<left<<setw(8)<<(count-pass)<<" |\n";
    cout<<"  +-----------------------------+----------+\n\n";
}

void feePayment(int roll){
    cout<<"\n";
    box("FEE PAYMENT MODULE",'=');
    cout<<"  +--------------------------------------+----------+\n";
    cout<<"  | Description                          | Amount   |\n";
    cout<<"  +--------------------------------------+----------+\n";
    cout<<"  | Tuition Fee                          | Rs.35000 |\n";
    cout<<"  | Lab Charges                          | Rs. 8000 |\n";
    cout<<"  | Library Fee                          | Rs. 4000 |\n";
    cout<<"  | Sports Fee                           | Rs. 3000 |\n";
    cout<<"  +--------------------------------------+----------+\n";
    cout<<"  | TOTAL                                | Rs.50000 |\n";
    cout<<"  +--------------------------------------+----------+\n";
    cout<<"\n  Roll No "<<roll<<" --> *** PAYMENT SUCCESSFUL (Simulated) ***\n\n";
}

class Teacher{
    string password="teacher123";
public:
    bool login(){
        string pass;
        cout<<"  Enter Teacher Password : ";cin>>pass;
        return pass==password;
    }
    void menu(){
        int ch;
        do{
            cout<<"\n";
            box("TEACHER MENU",'=');
            cout<<"  [1]  Add Student Record\n";
            cout<<"  [2]  Display All Records\n";
            cout<<"  [3]  Search Student by Roll No\n";
            cout<<"  [4]  View Class Statistics\n";
            cout<<"  [5]  Logout\n";
            line('-');
            cout<<"  Choice : ";cin>>ch;
            cout<<"\n";
            if(ch==1){
                box("ADD STUDENT RECORD",'-');
                try{
                    students[count].enter();
                    count++;
                    cout<<"\n";
                    center("*** Record Added Successfully! ***");
                }catch(exception &e){

                    cout<<"\n  ERROR: "<<e.what()<<"\n";
                }
            }else if(ch==2){
                box("ALL STUDENT RECORDS",'-');
                if(count==0)cout<<"  No records found.\n";
                for(int i=0;i<count;i++){
                    cout<<"\n  Record #"<<i+1<<"\n";
                    students[i].display();
                }
            }else if(ch==3){
                int r;cout<<"  Enter Roll No to Search : ";cin>>r;
                bool found=false;
                for(int i=0;i<count;i++){
                    if(students[i].getRoll()==r){students[i].displayReport();found=true;break;}
                }
                if(!found)cout<<"\n  *** Student Not Found! ***\n";
            }else if(ch==4){
                stats();
            }
        }while(ch!=5);
    }
};

class Student{
public:
    void menu(){
        int ch;
        do{
            cout<<"\n";
            box("STUDENT MENU",'=');
            cout<<"  [1]  View My Report Card\n";
            cout<<"  [2]  View Class Statistics\n";
            cout<<"  [3]  Pay Academic Fee\n";
            cout<<"  [4]  Logout\n";
            line('-');
            cout<<"  Choice : ";cin>>ch;
            cout<<"\n";
            if(ch==1){
                int r,c,s;
                cout<<"  Enter Roll No      : ";cin>>r;
                cout<<"  Enter Class        : ";cin>>c;
                cout<<"  Enter Sec Code     : ";cin>>s;
                bool found=false;
                for(int i=0;i<count;i++){
                    if(students[i].getRoll()==r && students[i].getClass()==c && students[i].getSecCode()==s){

                        students[i].displayReport();found=true;break;
                    }
                }
                if(!found)cout<<"\n  *** Invalid Credentials! ***\n";
            }else if(ch==2){
                stats();
            }else if(ch==3){
                int r;cout<<"  Enter Your Roll No : ";cin>>r;
                feePayment(r);
            }
        }while(ch!=4);
    }
};

int main(){
    system("cls");
    cout<<"\n\n";
    line('*');
    center("JAYPEE INSTITUTE OF INFORMATION TECHNOLOGY");
    center("Sector-128, Noida");
    line('*');
    cout<<"\n";
    line('=');
    center("STUDENT REPORT CARD MANAGEMENT SYSTEM");
    center("SDF Lab-2  |  Submitted To: Prof. Noor Mohammad");
    line('=');
    cout<<"\n";
    center("Anshul Rastogi | Ansh Mittal | Tanmay Gupta | Nikunj Agrawal");
    cout<<"\n";
    line('=');

    int choice;
    do{
        cout<<"\n";
        box("MAIN MENU",'=');
        cout<<"  [1]  Teacher Login\n";
        cout<<"  [2]  Student Login\n";
        cout<<"  [3]  Public  (View Class Stats)\n";
        cout<<"  [4]  Exit\n";
        line('-');
        cout<<"  Enter Choice : ";cin>>choice;
        cout<<"\n";
        if(choice==1){
            box("TEACHER LOGIN",'-');
            Teacher t;
            if(t.login()){
                center("*** Login Successful! Welcome, Teacher! ***");
                t.menu();
            }else{
                center("*** Wrong Password! Access Denied. ***");
            }
        }else if(choice==2){
            box("STUDENT LOGIN",'-');
            Student s;
            s.menu();
        }else if(choice==3){
            stats();
        }else if(choice==4){
            cout<<"\n";
            line('*');
            center("THANK YOU! GOODBYE!");
            center("JIIT - SDF Lab 2");
            line('*');
            cout<<"\n";
        }
    }while(choice!=4);
    return 0;
}
