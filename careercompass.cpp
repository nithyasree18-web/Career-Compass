// CareerCompass - Students Career Recommendation System
// C++98 compatible. Save as careercompass.cpp
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
using namespace std;

const int NA=4, NI=6, NS=8;
const string APT[NA]={"Mathematics","Logical Reasoning","Creativity","Communication"};
const string INTN[NI]={"Realistic","Investigative","Artistic","Social","Enterprising","Conventional"};
const string SKL[NS]={"C/C++","Python","SQL/Databases","Web Technologies","Networking","Statistics","UI/UX Design","Linux/Cloud"};
const int WEEKS[NS]={3,4,3,3,4,3,3,4};

struct Career { string name,desc; double aw[NA],iw[NI]; int req[NS]; };
struct Student { string name; double apt[NA]; int interest[NI],skill[NS]; };
struct Result { int index; double aptFit,intFit,skillFit,current,potential; };

void addCareer(vector<Career>& v,string n,string d,
  double a0,double a1,double a2,double a3,
  double i0,double i1,double i2,double i3,double i4,double i5,
  int s0,int s1,int s2,int s3,int s4,int s5,int s6,int s7) {
  Career c; c.name=n; c.desc=d;
  double a[NA]={a0,a1,a2,a3}, in[NI]={i0,i1,i2,i3,i4,i5};
  int sk[NS]={s0,s1,s2,s3,s4,s5,s6,s7};
  for(int i=0;i<NA;i++) c.aw[i]=a[i];
  for(int i=0;i<NI;i++) c.iw[i]=in[i];
  for(int i=0;i<NS;i++) c.req[i]=sk[i];
  v.push_back(c);
}
vector<Career> loadCareers() {
  vector<Career> c;
  addCareer(c,"Software Developer","Build software applications",.8,.9,.4,.3,0,.9,.2,0,.2,.4,4,3,3,3,0,0,1,0);
  addCareer(c,"Data Scientist","Find patterns and insights in data",.9,.9,.3,.4,0,1,0,0,.2,.5,1,4,4,0,0,4,0,0);
  addCareer(c,"AI / ML Engineer","Develop intelligent systems",1,1,.4,.3,0,1,0,0,.2,.3,4,5,3,0,0,4,0,2);
  addCareer(c,"Cyber Security Analyst","Protect systems and information",.3,1,.2,.3,.3,.9,0,0,0,.5,3,2,2,0,5,0,0,4);
  addCareer(c,"Web / UI-UX Designer","Design useful digital experiences",.2,.4,1,.6,0,.2,1,.3,.4,0,1,1,1,5,0,0,5,0);
  addCareer(c,"Embedded / IoT Engineer","Connect software with hardware",.8,.9,.3,.2,1,.7,.1,0,.2,.2,5,2,0,0,3,0,0,3);
  addCareer(c,"Cloud / DevOps Engineer","Build and maintain cloud systems",.3,.9,.2,.3,.2,.7,0,0,.2,.8,2,3,2,1,4,0,0,5);
  addCareer(c,"Game Developer","Create interactive games",.5,.8,1,.4,.2,.6,.9,.2,.2,0,5,2,0,3,0,0,4,0);
  addCareer(c,"Business / Data Analyst","Convert business needs into insights",.8,.6,.3,1,0,.3,0,.5,1,.8,1,2,4,1,0,4,0,0);
  addCareer(c,"Network Engineer","Design and manage networks",.2,.9,.1,.3,.8,.4,0,.1,.2,1,1,0,0,0,5,0,0,3);
  addCareer(c,"Research Scientist","Investigate and test new ideas",1,1,.6,.7,0,1,.3,.2,.2,.4,2,4,2,0,0,5,0,1);
  return c;
}
double aptitudeFit(const Student& s,const Career& c) {
  double n=0,d=0; for(int i=0;i<NA;i++){n+=c.aw[i]*s.apt[i]/100.0;d+=c.aw[i];}
  return d>0?n/d:0;
}
double interestFit(const Student& s,const Career& c) {
  double n=0,d=0; for(int i=0;i<NI;i++){n+=c.iw[i]*(s.interest[i]-1)/4.0;d+=c.iw[i];}
  return d>0?n/d:0;
}
double skillFit(const Student& s,const Career& c) {
  double n=0,d=0; for(int i=0;i<NS;i++) if(c.req[i]>0) {
    n+=c.req[i]*min(1.0,s.skill[i]/double(c.req[i])); d+=c.req[i];
  }
  return d>0?n/d:0;
}
bool higherFit(const Result& a,const Result& b){return a.current>b.current;}
vector<Result> recommend(const Student& s,const vector<Career>& careers) {
  vector<Result> r;
  for(int i=0;i<(int)careers.size();i++) {
    Result x; x.index=i; x.aptFit=aptitudeFit(s,careers[i]);
    x.intFit=interestFit(s,careers[i]); x.skillFit=skillFit(s,careers[i]);
    x.current=100*(.35*x.aptFit+.35*x.intFit+.30*x.skillFit);
    x.potential=100*(.35*x.aptFit+.35*x.intFit+.30);
    r.push_back(x);
  }
  sort(r.begin(),r.end(),higherFit); return r;
}
int readNumber(string prompt,int low,int high) {
  int x;
  while(true) {
    cout<<prompt;
    if(cin>>x && x>=low && x<=high) return x;
    cout<<"Please enter a value from "<<low<<" to "<<high<<".\n";
    cin.clear(); cin.ignore(10000,'\n');
  }
}
void readStudent(Student& s) {
  cout<<"Student name: "; cin.ignore(10000,'\n'); getline(cin,s.name);
  if(s.name.empty()) s.name="Student";
  cout<<"\nAPTITUDE SCORES (0-100)\n";
  for(int i=0;i<NA;i++) s.apt[i]=readNumber(APT[i]+": ",0,100);
  cout<<"\nINTEREST RATINGS (1-5)\n";
  for(int i=0;i<NI;i++) s.interest[i]=readNumber(INTN[i]+": ",1,5);





 cout<<"\nCURRENT SKILL LEVELS (0-5)\n";
 for(int i=0;i<NS;i++) s.skill[i]=readNumber(SKL[i]+": ",0,5);
}
void setDemo(Student& s,int id) {
  s.name="Student";
  for(int i=0;i<NA;i++) s.apt[i]=60;
  for(int i=0;i<NI;i++) s.interest[i]=3;
  for(int i=0;i<NS;i++) s.skill[i]=1;
  if(id==0){s.name="Arun (maths + research mind)";s.apt[0]=95;s.apt[1]=92;s.apt[2]=80;s.apt[3]=100;s.interest[1]=5;s.interest[2]=
       4;s.interest[3]=4;s.interest[5]=4;s.skill[0]=2;s.skill[1]=4;s.skill[5]=1;s.skill[6]=2;}
  if(id==1){s.name="Divya (creative designer)";s.apt[2]=98;s.apt[3]=88;s.interest[2]=5;s.interest[3]=4;s.skill[3]=4;s.skill[6]=4;}
  if(id==2){s.name="Karthik (hardware tinkerer)";s.apt[0]=85;s.apt[1]=90;s.interest[0]=5;s.skill[0]=4;s.skill[4]=3;s.skill[7]=3;}
  if(id==3){s.name="Meena (security minded)";s.apt[1]=96;s.interest[1]=5;s.interest[5]=4;s.skill[4]=4;s.skill[7]=4;s.skill[0]=3;}
  if(id==4){s.name="Ravi (business communicator)";s.apt[0]=85;s.apt[3]=98;s.interest[4]=5;s.interest[5]=4;s.skill[2]=4;s.skill[5]=3;}
}
void printReport(const Student& s,const vector<Career>& cs) {
  vector<Result> r=recommend(s,cs);
  cout<<"\nStudent: "<<s.name<<"\nTOP CAREER MATCHES\n";
  cout<<left<<setw(4)<<"No."<<setw(30)<<"Career"<<right<<"Fit\n";
  for(int i=0;i<3;i++) {
    cout<<left<<setw(4)<<i+1<<setw(30)<<cs[r[i].index].name<<right
         <<fixed<<setprecision(1)<<r[i].current<<"% [";
    int bars=(int)(r[i].current/5); for(int b=0;b<20;b++) cout<<(b<bars?'#':'-');
    cout<<"]\n";
  }
  const Career& top=cs[r[0].index];
  cout<<"\nTOP RECOMMENDATION: "<<top.name<<"\n"<<top.desc<<"\n";
  cout<<"Potential fit after closing skill gaps: "<<fixed<<setprecision(1)<<r[0].potential<<"%\n";
  cout<<"Confidence: "<<(r.size()>1 && r[0].current-r[1].current>=5?"Clear match":"Close competition")<<"\n";
  cout<<"SKILL-GAP ROADMAP\n";
  int total=0;
  for(int i=0;i<NS;i++) {
    int gap=top.req[i]-s.skill[i];
    if(top.req[i]>0 && gap>0) {
      int w=gap*WEEKS[i]; total+=w;
      cout<<"- "<<SKL[i]<<": learn "<<gap<<" level(s), about "<<w<<" weeks\n";
    }
  }
  if(total==0) cout<<"No skill gaps identified for this career.\n";
  else cout<<"Estimated learning time: "<<total<<" weeks\n";
  ofstream fout("career_report.txt",ios::app);
  if(fout) {
    fout<<"\nStudent: "<<s.name<<"\nTOP CAREER: "<<top.name
         <<"\nCurrent Fit: "<<fixed<<setprecision(1)<<r[0].current
         <<"%\nPotential Fit: "<<r[0].potential<<"%\n";
    fout<<"Skill-gap roadmap:\n";
    for(int i=0;i<NS;i++) {
      int gap=top.req[i]-s.skill[i];
      if(top.req[i]>0 && gap>0) fout<<SKL[i]<<": "<<gap<<" level(s), "<<gap*WEEKS[i]<<" weeks\n";
    }
  }
}
void compareDemos(const vector<Career>& cs) {
  cout<<"\nStudent                             Top career                        Fit\n";
  for(int i=0;i<5;i++) {
    Student s; setDemo(s,i); vector<Result> r=recommend(s,cs);
    cout<<left<<setw(32)<<s.name<<setw(34)<<cs[r[0].index].name
         <<right<<fixed<<setprecision(1)<<r[0].current<<"%\n";
  }
}
void whatIf(const Student& original,const vector<Career>& cs) {
  Student s=original;
  int k=readNumber("Select skill (1-8): ",1,8)-1;
  int level=readNumber("New skill level (0-5): ",0,5);
  vector<Result> before=recommend(s,cs); s.skill[k]=level;
  vector<Result> after=recommend(s,cs);
  cout<<"\nSkill updated: "<<SKL[k]<<"\nBefore: "<<cs[before[0].index].name
        <<" ("<<fixed<<setprecision(1)<<before[0].current<<"%)\n";
  cout<<"After : "<<cs[after[0].index].name<<" ("<<after[0].current<<"%)\n";
}
int main() {
  vector<Career> careers=loadCareers(); Student current; setDemo(current,0);
  while(true) {
    cout<<"\n****************************************************\n";
    cout<<" CAREERCOMPASS - Students Career Recommendation System\n";
    cout<<"****************************************************\n";
    cout<<"1. Enter a new student profile\n2. Run a demo student profile\n";
    cout<<"3. Compare all demo students\n4. What-if skill simulator\n5. Exit\n";
    int choice=readNumber("Enter choice (1-5): ",1,5);
    if(choice==1){readStudent(current);printReport(current,careers);}
    else if(choice==2){int id=readNumber("Choose demo student (1-5): ",1,5)-1;setDemo(current,id);printReport(current,careers);}
    else if(choice==3) compareDemos(careers);
    else if(choice==4) whatIf(current,careers);
    else {cout<<"Thank you for using CareerCompass.\n";break;}
  }
  return 0;
}

