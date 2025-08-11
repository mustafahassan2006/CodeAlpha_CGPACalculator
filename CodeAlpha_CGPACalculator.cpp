#include<iostream>
#include<string>
#include<cctype>
using namespace std;
string get_valid_grade();
string lower_string(string word);
class smester{
    protected:
    string *courses;
    string *grades;
    float *credit_hours;
    float sum_of_grade_points;
    float sgpa;
    int size;
    int total_crdt_hrs=0;
    int Sem_Num;
    public:
    smester(){
        sum_of_grade_points=0;
    }
    smester(int size_,int sem_num){
        size=size_;
        Sem_Num=sem_num;
        courses = new string[size];
        grades = new string[size];
        credit_hours = new float[size];
        sum_of_grade_points=0;
    }
    void get_info(){
        for(int i=0; i<size; i++){
            cout<<"Please Enter Course Name: ";
            cin.ignore();
            getline(cin,courses[i]);
            cout<<"Please Eenter Course Credit Hours: ";
            cin>>credit_hours[i];
            grades[i]=get_valid_grade();
        }
    }
    protected:
    void sum_grade_point(){
        for (int i = 0; i < size; i++){
            if (grades[i]=="a"){
                sum_of_grade_points=sum_of_grade_points+(4.0*credit_hours[i]);
            }
            else if (grades[i]=="a-"){
                sum_of_grade_points=sum_of_grade_points+(3.7*credit_hours[i]);
            }
            else if (grades[i]=="b+"){
                sum_of_grade_points=sum_of_grade_points+(3.3*credit_hours[i]);
            }
            else if (grades[i]=="b"){
                sum_of_grade_points=sum_of_grade_points+(3.0*credit_hours[i]);
            }
            else if (grades[i]=="b-"){
                sum_of_grade_points=sum_of_grade_points+(2.7*credit_hours[i]);
            }
            else if (grades[i]=="c+"){
                sum_of_grade_points=sum_of_grade_points+(2.3*credit_hours[i]);
            }
            else if (grades[i]=="c"){
                sum_of_grade_points=sum_of_grade_points+(2.0*credit_hours[i]);
            }
            else if (grades[i]=="c-"){
                sum_of_grade_points=sum_of_grade_points+(1.7*credit_hours[i]);
            }
            else if (grades[i]=="f"){
                sum_of_grade_points=sum_of_grade_points+(0.0*credit_hours[i]);
            }           
        }
    }
    public:
    void calculate_sgpa(){
        for (int i = 0; i < size; i++){
            total_crdt_hrs=total_crdt_hrs+credit_hours[i];
        }
        sum_grade_point();
        sgpa=sum_of_grade_points/total_crdt_hrs; 
    }
    void display_details(){
        cout<<"-+-+-+-+Semester "<<Sem_Num<<" -+-+-+-+"<<endl;
        for (int i = 0; i < size; i++)
        {
            cout<<"Course Name: "<<courses[i]<<"\nGrade: "<<grades[i]<<endl;
        }
        cout<<"SGPA: "<<sgpa<<endl;
    }
    float get_Gp(){
        return sum_of_grade_points;
    }
    int get_crdt_hrs(){
        return total_crdt_hrs;
    }

};
int main(){
    int num_semesters;
    float CGPA=0;
    int total_crdt_hrs=0;
    float total_GP=0;
    cout<<"Total Number Of Semesters ";
    cin>>num_semesters;
    smester *semesters=new smester[num_semesters];
    for(int i=0; i<num_semesters; i++){
        int courses;
        cout<<"Number of courses studied in semester "<<(i+1)<<" : ";
        cin>>courses;
        semesters[i]=smester(courses,i+1);
        semesters[i].get_info();
        semesters[i].calculate_sgpa();
    }
    for (int i = 0; i < num_semesters; i++)
    {
        semesters[i].display_details();
        total_crdt_hrs=total_crdt_hrs+semesters[i].get_crdt_hrs();
        total_GP=total_GP+semesters[i].get_Gp();
    }
    CGPA=total_GP/total_crdt_hrs;
    cout<<"CGPA IS: "<<CGPA;
    
    return 0;
}
string lower_string(string word){
    for(int i=0; i<word.length();i++){
        word[i]=tolower(word[i]);
    }
    return word;
}
string get_valid_grade(){
    bool valid=true;
    string grade;
    do{
        if(!valid){
            cout<<"You have entered invalid grade"<<endl;
        }
        cout<<"Please Enter Earned Grade: ";
        cin>>grade;
        grade=lower_string(grade);
        valid=false;
    }while(!(grade=="a"||grade=="a-"||grade=="b+"||grade=="b"||grade=="b-"||grade=="c+"||grade=="c"||grade=="c-"||grade=="f"));
    return grade;
}   