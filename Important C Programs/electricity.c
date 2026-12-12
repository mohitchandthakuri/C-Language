#include<stdio.h>
float meter(float units);
int main()
{

    float units;

    printf("Note: This is for 5 Ampere household current.\n\n");
    printf("Enter electricity consumed in units: ");
    scanf("%f",&units);

    printf("The total payable amount for %.2f units is NPR %.2f",units,meter(units));

    return 0;
}


float meter(float units)
{


    float total_charge;

    if(units<=20)
    {
        float energy_charge=0;
        float monthly_charge=30.0;
        total_charge= units*energy_charge+monthly_charge;

    }else if(units>20 && units<=30)
    {
        float mini_energy_charge=3.0;
        float energy_charge=6.50;
        float monthly_charge=50.0;
        total_charge= (units-20)*energy_charge+20*3.0+monthly_charge;
    
    }else if(units>30 && units<=50)
    {
        float mini_energy_charge=3.0;
        float energy_charge=8.0;
        float monthly_charge=50.0;
        total_charge= (units-30)*energy_charge+10*6.50+20*3.0+monthly_charge;
    
    }else if(units>50 && units<=100)
    {
        float mini_energy_charge=3.0;
        float energy_charge=9.50;
        float monthly_charge=75.0;
        total_charge= (units-50)*energy_charge+20*8.0+10*6.50+20*3.0+monthly_charge;

    }else if(units>100 && units<=250)
    {
        float mini_energy_charge=3.0;
        float energy_charge=9.50;
        float monthly_charge=100.0;
        total_charge= (units-100)*energy_charge+50*9.50+20*8.0+10*6.50+20*3.0+monthly_charge;

    }else if(units>250)
    {
        float mini_energy_charge=3.0;
        float energy_charge=11.0;
        float monthly_charge=150.0;
        total_charge= (units-250)*energy_charge+ 150*9.50+50*9.50+20*8.0+10*6.50+20*3.0+monthly_charge;
    }
    else
    {
    printf("Invalid Input!");
    }

    return total_charge;
    
}