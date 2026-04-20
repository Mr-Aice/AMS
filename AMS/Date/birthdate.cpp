#include "admdate.cpp"


Date DOB(Date cDate){
    int birthyear, birthmonth, birthday;
    Date bDate;
strting:
do{
    cout<<"Birth Year: ";
    cin>>birthyear;
        //Year must be less than 2024 and greater than 1900
    if (!(birthyear>=1900 && birthyear<=cDate.getyear())){
        cout<<"\n Wrong Year.\n Year must be greater than 1900 and less than Current Year\n"<<endl;
    }
}
while(!(birthyear>=1900 && birthyear<=cDate.getyear()));

//Birth Month

if(cDate.getyear() == birthyear){
do {
    cout<<"Birth Month: ";
    cin>>birthmonth;
    if(!(birthmonth>=1 && birthmonth<=cDate.getmonth())){
        cout<<"\nIncorrect Birth Month.\nPlease Try again.\n\n"<<endl;
        goto strting;
    };
}
while(!(birthmonth>=1 && birthmonth<=cDate.getmonth()));
}

else{
    do{
cout<<"Birth Month: ";
    cin>>birthmonth;
if (!(birthmonth>=1 && birthmonth<=12)){
        cout<<"\n Wrong Month.\n\n"<<endl;
        goto strting;
    }
    }
while(!(birthmonth>=1 && birthmonth<=12));
};


// Birth Day
if((birthyear == cDate.getyear() && birthmonth == cDate.getmonth())){
    do{
        cout<<"Birth Day: ";
        cin>>birthday;
        if(!(birthday>=1 && birthday<=cDate.getday())){
            cout<<"\n Wrong Day.\nPlease Try Again.\n\n"<<endl;
            goto strting;
        };
    }
    while(!(birthday>=1 && birthday<=cDate.getday()));
}
else{
    do{
        cout<<"Birth Day: ";
        cin>>birthday;
        if(!((birthday>=1 && birthday<=limit[birthmonth]) || (birthday==29 && birthmonth == 2 && birthyear%4 == 0))){
            cout<<"\n Wrong Birth Day.\n Please Try Again.\n\n"<<endl;
            goto strting;
        };
    }
    while (!((birthday>=1 && birthday<=limit[birthmonth]) || (birthday==29 && birthmonth == 2 && birthyear%4 == 0)));
};

bDate.set(birthday, birthmonth, birthyear);
return bDate;
};