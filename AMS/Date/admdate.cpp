#include "datesave.cpp"
#include <ctime>
using namespace std;

Date setdate(){
    Date admDate;
    int day1, month1, year1;
    int adm_y, adm_m, adm_d;
    time_t Closingtime;
	time(&Closingtime);					 
	tm *currdate = localtime(&Closingtime); 
	year1 = currdate->tm_year + 1900;	 
	month1 = currdate->tm_mon + 1;		 
	day1 = currdate->tm_mday;				

    

    // ......................Closing Date.....................
    cout<<"<..........Admission Closing Date...........>\n"<<endl;

    // Year
admy:
    cout<<"Closing Year: ";
    cin>>adm_y;
    if(!(adm_y >= year1)){
        cout << "\n Wrong Year.\n Year must be greater than " << year1 << endl;
        goto admy;
    }

//Month

admm:
    cout << "Closing Month: ";
    cin >> adm_m;
    if (adm_y == year1){
        if (!(adm_m >= month1 && adm_m <= 12)){
            cout << "\n Wrong Month.\nTry Again\n" << endl;
            goto admm;
        }
    }
    else{
        if (!(adm_m >= 1 && adm_m <= 12)){
            cout << "\n Wrong Month.\nTry Again\n\n" << endl;
            goto admm;
        }
    }


//Day

admd:
    cout<<"\nClosing Day: ";
    cin>>adm_d;
    if (adm_y == year1){
        if (adm_m == month1){
            if(adm_y %4 == 0 && adm_m == 2){
                if (!(adm_d >= day1 && adm_d <= 29)){
                    cout << "\nIncorrect Closing Day.\n Please Try Again\n";
                    goto admd;
                }
            }
            else if (!(adm_d >= day1 && adm_d <= limit[adm_m])){
                cout << "\nIncorrect Closing Day.\n Please Try Again\n";
                goto admd;
            }  
        }
        else{
            if (!(adm_d >= 1 && adm_d <= limit[adm_m])){
                cout << "\nIncorrect Closing Day.\n Please Try Again\n";
                goto admd;
            }
        }
        }
        else {
            if ((adm_y % 4 == 0 && adm_m == 2)) {
                if (!(adm_d >= 1 && adm_d <= 29)) {
                    cout << "\nIncorrect Closing Day.\nPlease Try Again\n";
                    goto admd;
                }
            }
            else {
                if (!(adm_d >= 1 && adm_d <= limit[adm_m])) {
                    cout << "\nIncorrect Closing Day.\nPlease Try Again\n";
                    goto admd;
                }
            }
        }
        


admDate.set(adm_d, adm_m, adm_y);
return admDate;
}

