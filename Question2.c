#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ACCOUNTS 200
#define MAX_TXNS 500
#define NAME_LEN 100
#define DATE_LEN 64

typedef enum{SAVINGS=1, CURRENT=2, FIXED=3} AcctType;
const char *acct_type_name[] ={"--","Savings","Current","Fixed Deposit"};

typedef struct{
    char date[DATE_LEN];
    char type[16]; 
    double amount;
} Transaction;

typedef struct{
    int acc_no;
    char name[NAME_LEN];
    AcctType type;
    double balance;
    char creation_date[DATE_LEN];
    char last_txn_date[DATE_LEN];
    Transaction txns[MAX_TXNS];
    int txn_count;
} Account;

Account accounts[MAX_ACCOUNTS];
int acc_count = 0;
int next_acc_no = 1001;


double min_balance(AcctType t){
    if (t==SAVINGS) return 1000.0;
    if (t==CURRENT) return 5000.0;
    return 10000.0;
}
double interest_rate(AcctType t){
    if (t==SAVINGS) return 0.04;
    if (t==FIXED) return 0.07;
    return 0.0;
}


void now_str(char *buf, int len){
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(buf, len, "%Y-%m-%d %H:%M:%S", tm);
}
int read_int(const char *prompt);
double read_double(const char *prompt);
void read_string(const char *prompt, char *buf, int buflen);

void create_account();
void show_accounts();
Account* find_account_by_no(int acc_no);
void deposit();
void withdraw();
void show_account_txns();
void apply_interest_all();
void last_txn_update(Account *a, const char *date);

int main(){
    int ch;
    while (1){
        printf("\n--- Bank Account Management ---\n");
        printf("1. Create account\n2. Show accounts\n3. Deposit\n4. Withdraw\n5. Show transactions\n6. Apply interest to all (simulate)\n7. Exit\nChoose: ");
        if (scanf("%d",&ch)!=1){ while(getchar()!='\n'); continue; }
        getchar();
        switch(ch){
            case 1: create_account(); break;
            case 2: show_accounts(); break;
            case 3: deposit(); break;
            case 4: withdraw(); break;
            case 5: show_account_txns(); break;
            case 6: apply_interest_all(); break;
            case 7: printf("Bye.\n"); exit(0);
            default: printf("Invalid.\n");
        }
    }
    return 0;
}

int read_int(const char *prompt){
    int x;
    while (1){
        printf("%s", prompt);
        if (scanf("%d", &x)==1){ getchar(); return x; }
        while(getchar()!='\n');
        printf("Invalid.\n");
    }
}
double read_double(const char *prompt){
    double d;
    while (1){
        printf("%s", prompt);
        if (scanf("%lf",&d)==1){ getchar(); return d; }
        while(getchar()!='\n'); printf("Invalid.\n");
    }
}
void read_string(const char *prompt, char *buf, int buflen){
    printf("%s", prompt);
    if (fgets(buf, buflen, stdin)){
        size_t l=strlen(buf); if (l && buf[l-1]=='\n') buf[l-1]=0;
    }
}

void create_account(){
    if (acc_count >= MAX_ACCOUNTS){ printf("Cannot create more accounts.\n"); return; }
    Account a;
    a.acc_no = next_acc_no++;
    read_string("Account holder name: ", a.name, NAME_LEN);
    printf("Select account type:\n1. Savings\n2. Current\n3. Fixed Deposit\nChoice: ");
    int t; if (scanf("%d",&t)!=1){ while(getchar()!='\n'); printf("Cancelled.\n"); return;}
    getchar();
    if (t<1 || t>3){ printf("Invalid type.\n"); return; }
    a.type = (AcctType)t;
    double init = read_double("Initial deposit amount: ");
    if (init < min_balance(a.type)){
        printf("Initial deposit must be at least %.2f for %s\n", min_balance(a.type), acct_type_name[a.type]);
        return;
    }
    a.balance = init;
    now_str(a.creation_date, DATE_LEN);
    strcpy(a.last_txn_date, a.creation_date);
    a.txn_count = 0;
    Transaction tr ={0};
    strncpy(tr.date, a.creation_date, DATE_LEN-1);
    strcpy(tr.type, "Deposit");
    tr.amount = init;
    a.txns[a.txn_count++] = tr;
    accounts[acc_count++] = a;
    printf("Account created. Acc No: %d Type: %s Balance: %.2f Created: %s\n",
           a.acc_no, acct_type_name[a.type], a.balance, a.creation_date);
}

Account* find_account_by_no(int acc_no){
    for (int i=0;i<acc_count;i++) if (accounts[i].acc_no == acc_no) return &accounts[i];
    return NULL;
}

void deposit(){
    int acc_no = read_int("Enter account number: ");
    Account *a = find_account_by_no(acc_no);
    if (!a){ printf("Account not found.\n"); return; }
    double amount = read_double("Amount to deposit: ");
    if (amount <= 0){ printf("Invalid amount.\n"); return; }
    a->balance += amount;
    char dt[DATE_LEN]; now_str(dt, DATE_LEN);
    Transaction tr; strncpy(tr.date, dt, DATE_LEN-1); strcpy(tr.type, "Deposit"); tr.amount = amount;
    if (a->txn_count < MAX_TXNS) a->txns[a->txn_count++] = tr;
    last_txn_update(a, dt);
    printf("Deposit successful. New balance: %.2f\n", a->balance);
}

void withdraw(){
    int acc_no = read_int("Enter account number: ");
    Account *a = find_account_by_no(acc_no);
    if (!a){ printf("Account not found.\n"); return; }
    double amount = read_double("Amount to withdraw: ");
    if (amount <= 0){ printf("Invalid amount.\n"); return; }
    double after = a->balance - amount;
    if (after < min_balance(a->type)){
        printf("Cannot withdraw: minimum balance requirement of %.2f for %s.\n", min_balance(a->type), acct_type_name[a->type]);
        return;
    }
    a->balance = after;
    char dt[DATE_LEN]; now_str(dt, DATE_LEN);
    Transaction tr; strncpy(tr.date, dt, DATE_LEN-1); strcpy(tr.type, "Withdrawal"); tr.amount = amount;
    if (a->txn_count < MAX_TXNS) a->txns[a->txn_count++] = tr;
    last_txn_update(a, dt);
    printf("Withdrawal successful. New balance: %.2f\n", a->balance);
}

void show_accounts(){
    if (acc_count==0){ printf("No accounts.\n"); return; }
    printf("AccNo\tName\t\tType\tBalance\tCreated\t\t\tLastTxn\n");
    for (int i=0;i<acc_count;i++){
        Account *a=&accounts[i];
        printf("%d\t%-12s\t%s\t%.2f\t%s\t%s\n",
               a->acc_no, a->name, acct_type_name[a->type], a->balance, a->creation_date, a->last_txn_date);
    }
}

void show_account_txns(){
    int acc_no = read_int("Enter account number: ");
    Account *a = find_account_by_no(acc_no);
    if (!a){ printf("Not found.\n"); return; }
    printf("Transactions for %d (%s):\n", a->acc_no, a->name);
    printf("Date\t\t\tType\tAmount\n");
    for (int i=0;i<a->txn_count;i++){
        printf("%s\t%s\t%.2f\n", a->txns[i].date, a->txns[i].type, a->txns[i].amount);
    }
}

void apply_interest_all(){
    for (int i=0;i<acc_count;i++){
        Account *a = &accounts[i];
        double r = interest_rate(a->type);
        if (r > 0.0){
            double interest = a->balance * r; 
            a->balance += interest;
            char dt[DATE_LEN]; now_str(dt, DATE_LEN);
            Transaction tr; strncpy(tr.date, dt, DATE_LEN-1); strcpy(tr.type, "Interest"); tr.amount = interest;
            if (a->txn_count < MAX_TXNS) a->txns[a->txn_count++] = tr;
            last_txn_update(a, dt);
            printf("Applied %.2f interest to Acc %d, new balance %.2f\n", interest, a->acc_no, a->balance);
        }
    }
}

void last_txn_update(Account *a, const char *date){
    strncpy(a->last_txn_date, date, DATE_LEN-1);
}
