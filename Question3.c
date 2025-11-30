#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EMP 300
#define NAME_LEN 100
#define DATE_LEN 16
#define EMAIL_LEN 100
#define PHONE_LEN 32

typedef struct{
    int id;
    char name[NAME_LEN];
    char department[32];
    char designation[32];
    double salary;
    char joining[DATE_LEN]; 
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
} Employee;

Employee emps[MAX_EMP];
int emp_count = 0;
int next_emp_id = 5001;

void read_string(const char *prompt, char *buf, int buflen);
int read_int(const char *prompt);
double read_double(const char *prompt);
int year_from_date(const char *datestr);
int monthday_from_date(const char *datestr, int *mon, int *day);
int years_since_joining(const char *datestr);
void add_employee();
void list_employees();
void stats_by_department();
void appraisal();
void search_menu();
void search_by_department();
void search_by_designation();
void search_by_experience();
void promotion_eligibles();

int main(){
    int ch;
    while (1){
        printf("\n--- Employee Record System ---\n");
        printf("1. Add employee\n2. List employees\n3. Dept-wise salary stats\n4. Apply annual appraisal\n5. Search (dept/designation/experience)\n6. Show promotion eligibles (>3 years)\n7. Exit\nChoose: ");
        if (scanf("%d",&ch)!=1){ while(getchar()!='\n'); continue; }
        getchar();
        switch(ch){
            case 1: add_employee(); break;
            case 2: list_employees(); break;
            case 3: stats_by_department(); break;
            case 4: appraisal(); break;
            case 5: search_menu(); break;
            case 6: promotion_eligibles(); break;
            case 7: printf("Bye.\n"); exit(0);
            default: printf("Invalid.\n");
        }
    }
    return 0;
}

void read_string(const char *prompt, char *buf, int buflen){
    printf("%s", prompt);
    if (fgets(buf, buflen, stdin)){
        size_t l=strlen(buf); if (l && buf[l-1]=='\n') buf[l-1]=0;
    }
}
int read_int(const char *prompt){
    int x; while(1){ printf("%s", prompt); if (scanf("%d",&x)==1){ getchar(); return x; } while(getchar()!='\n'); }
}
double read_double(const char *prompt){
    double d; while(1){ printf("%s", prompt); if (scanf("%lf",&d)==1){ getchar(); return d; } while(getchar()!='\n'); }
}

int year_from_date(const char *datestr){
    int y=0;
    if (sscanf(datestr, "%d-%*d-%*d", &y)==1) return y;
    return 0;
}
int monthday_from_date(const char *datestr, int *mon, int *day){
    if (sscanf(datestr, "%d-%d-%d", & (int){0}, mon, day) >= 1){
    }
    int y,m,d;
    if (sscanf(datestr, "%d-%d-%d", &y,&m,&d)==3){ *mon=m; *day=d; return 1; }
    return 0;
}
int years_since_joining(const char *datestr){
    struct tm tm_join ={0};
    int y,m,d;
    if (sscanf(datestr, "%d-%d-%d", &y,&m,&d) != 3) return 0;
    tm_join.tm_year = y - 1900; tm_join.tm_mon = m - 1; tm_join.tm_mday = d;
    time_t tjoin = mktime(&tm_join);
    time_t now = time(NULL);
    if (tjoin == (time_t)-1) return 0;
    double seconds = difftime(now, tjoin);
    int years = (int)(seconds / (365.25 * 24 * 3600));
    return years;
}


void add_employee(){
    if (emp_count >= MAX_EMP){ printf("Full.\n"); return; }
    Employee e;
    e.id = next_emp_id++;
    read_string("Name: ", e.name, NAME_LEN);
    read_string("Department (IT/HR/Finance/Marketing/Operations): ", e.department, sizeof(e.department));
    read_string("Designation (Intern/Junior/Senior/Manager/Director): ", e.designation, sizeof(e.designation));
    e.salary = read_double("Salary: ");
    read_string("Date of joining (YYYY-MM-DD): ", e.joining, DATE_LEN);
    read_string("Phone: ", e.phone, PHONE_LEN);
    read_string("Email: ", e.email, EMAIL_LEN);
    emps[emp_count++] = e;
    printf("Added ID %d\n", e.id);
}

void list_employees(){
    if (emp_count==0){ printf("No employees.\n"); return; }
    printf("ID\tName\tDept\tDesignation\tSalary\tJoinDate\tYearsExp\n");
    for (int i=0;i<emp_count;i++){
        printf("%d\t%-12s\t%-10s\t%-10s\t%.2f\t%s\t%d\n",
               emps[i].id, emps[i].name, emps[i].department, emps[i].designation,
               emps[i].salary, emps[i].joining, years_since_joining(emps[i].joining));
    }
}

void stats_by_department(){
    if (emp_count==0){ printf("No employees.\n"); return; }
    const char *depts[] ={"IT","HR","Finance","Marketing","Operations"};
    int n = 5;
    for (int i=0;i<n;i++){
        double sum=0; int cnt=0;
        for (int j=0;j<emp_count;j++){
            if (strcasecmp(emps[j].department, depts[i])==0){
                sum += emps[j].salary; cnt++;
            }
        }
        if (cnt>0) printf("%s: count=%d avg=%.2f min=%.2f max=%.2f\n", depts[i], cnt, sum/cnt,
                         ({ double min=1e18; for(int k=0;k<emp_count;k++) if(strcasecmp(emps[k].department,depts[i])==0 && emps[k].salary<min) min=emps[k].salary; min; }),
                         ({ double max=0; for(int k=0;k<emp_count;k++) if(strcasecmp(emps[k].department,depts[i])==0 && emps[k].salary>max) max=emps[k].salary; max; })
                         );
        else printf("%s: no employees\n", depts[i]);
    }
}

void appraisal(){
    if (emp_count==0){ printf("No employees.\n"); return; }
    printf("Applying appraisal: for each employee enter performance score 1-100.\n");
    for (int i=0;i<emp_count;i++){
        printf("Employee %d %s current salary %.2f\n", emps[i].id, emps[i].name, emps[i].salary);
        int perf = read_int("Performance (1-100): ");
        if (perf < 0) perf = 0; if (perf > 100) perf = 100;
        double inc_percent = 5.0 + (perf / 100.0) * 10.0;
        double inc = emps[i].salary * (inc_percent/100.0);
        emps[i].salary += inc;
        printf("Incremented by %.2f%% => new salary %.2f\n", inc_percent, emps[i].salary);
    }
}


void search_menu(){
    printf("1. By department\n2. By designation\n3. By minimum experience (years)\nChoose: ");
    int ch; if (scanf("%d",&ch)!=1){ while(getchar()!='\n'); return; }
    getchar();
    switch(ch){
        case 1: search_by_department(); break;
        case 2: search_by_designation(); break;
        case 3: search_by_experience(); break;
        default: printf("Invalid.\n");
    }
}

void search_by_department(){
    char q[32]; read_string("Department: ", q, sizeof(q));
    int found=0;
    for (int i=0;i<emp_count;i++){
        if (strcasecmp(emps[i].department, q)==0){
            printf("%d %s %s %.2f YearsExp:%d\n", emps[i].id, emps[i].name, emps[i].designation, emps[i].salary, years_since_joining(emps[i].joining));
            found++;
        }
    }
    if (!found) printf("No matches.\n");
}
void search_by_designation(){
    char q[32]; read_string("Designation: ", q, sizeof(q));
    int found=0;
    for (int i=0;i<emp_count;i++){
        if (strcasecmp(emps[i].designation, q)==0){
            printf("%d %s %s %.2f YearsExp:%d\n", emps[i].id, emps[i].name, emps[i].department, emps[i].salary, years_since_joining(emps[i].joining));
            found++;
        }
    }
    if (!found) printf("No matches.\n");
}
void search_by_experience(){
    int minyrs = read_int("Minimum years of experience: ");
    int found=0;
    for (int i=0;i<emp_count;i++){
        int yrs = years_since_joining(emps[i].joining);
        if (yrs >= minyrs){
            printf("%d %s %s %s %.2f YearsExp:%d\n", emps[i].id, emps[i].name, emps[i].department, emps[i].designation, emps[i].salary, yrs);
            found++;
        }
    }
    if (!found) printf("No matches.\n");
}

void promotion_eligibles(){
    int found=0;
    for (int i=0;i<emp_count;i++){
        int yrs = years_since_joining(emps[i].joining);
        if (yrs > 3){
            printf("%d %s Dept:%s Desig:%s Years:%d\n", emps[i].id, emps[i].name, emps[i].department, emps[i].designation, yrs);
            found++;
        }
    }
    if (!found) printf("No promotion-eligible employees.\n");
}
