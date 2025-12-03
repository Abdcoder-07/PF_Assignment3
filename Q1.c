#include <stdio.h>

void calculateRepayment(float loan,float rate,int yrs){
    static int yearNo=1;
    float payFixed = loan/1.005;
    float extraPay, remaining;

    printf("Enter Extra Yearly Amount (0 if none): ");
    scanf("%f",&extraPay);

    remaining = loan - (payFixed + extraPay);
    loan = remaining + (remaining * rate/100.0);

    if(yrs<=0){
        printf("Loan period completed. Remaining Loan = %.2f\n",remaining);
        return;
    }
    if(remaining<=0){
        printf("Loan fully repaid.\n");
        return;
    }

    printf("Year %d: Remaining Loan = %.2f\n",yearNo++,remaining);
    calculateRepayment(loan,rate,yrs-1);
}

int main(){
    float loanAmount,interestRate;
    int totalYears;

    printf("Enter Loan Amount: ");
    scanf("%f",&loanAmount);

    printf("Enter Interest Rate: ");
    scanf("%f",&interestRate);

    printf("Enter Number of Years: ");
    scanf("%d",&totalYears);

    calculateRepayment(loanAmount,interestRate,totalYears);

    return 0;
}
