#include <stdio.h>
#include <time.h>

int main()
{
    time_t m; //time_t is a data type and m is a variable
    struct tm *wow;

    time(&m);
    
    wow = localtime(&m);

    printf("Year: %d\n", wow->tm_year + 1900);
    printf("Month: %d\n", wow->tm_mon + 1);
    printf("Day: %d\n", wow->tm_mday);
    printf("Hour: %d\n", wow->tm_hour);
    printf("Minute: %d\n", wow->tm_min);
    printf("Second: %d\n", wow->tm_sec);

    return 0;
}