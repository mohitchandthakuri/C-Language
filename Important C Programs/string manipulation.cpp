#include<stdio.h>
#include<string.h>
int main(){

    int i,n;
    int countcapital=0;
    int countsmall=0;
    printf("Enter size of the array:");
    scanf("%d",&n);

    char kmc[n];

    printf("Enter any string:",n);
    scanf("%s",kmc);

    int length=strlen(kmc);

    for(i=0;i<length;i++){
    	
    	int ascii=kmc[i];

        if(ascii>=65 && ascii<=90){
        countcapital++;
        }
        else if(ascii>=97 && ascii<=122){
            countsmall++;  

    }

    printf("There are %d capital letters and %d small letters in %s\n",countcapital,countsmall);


}

return 0;
}


