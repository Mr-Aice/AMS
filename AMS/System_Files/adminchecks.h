#pragma once
#ifndef _ADMINCHECKS_H
#define _ADMINCHECKS_H
#include <iostream>
#include <iomanip>
#include <string>
#include "variables.h"
using namespace std;


void genheader(){
        cout<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------"<<endl;
        cout<<left<<setw(5)<<"Sr#"<<setw(nw)<<"Name"<<setw(snw)<<"Father's Name"<<setw(matricw)<<"SSC"<<setw(interw)<<"HSSC"<<setw(pw)<<"Province"<<setw(aw)<<"Aggregate"<<endl;
        cout<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------"<<endl;
}

class admin{
    private:
    string username;
    string password;

    public:
    admin(string username, string password){
        this->username = username;
        this->password = password;
    }
    
    string getusername() { return this->username; }

    string getpassword() { return this->password; }

    bool login(string username, string password){
        if(this->username == username && this->password == password) { return true; }
        else { return false; }

    }

};

bool cniccheck(string r){
	if (r[0]>'0'&&r[0]<='6'){
		int n=0;
        for (char c : r) {
            if (!isdigit(c)) { n++; } 
        }

        if(n!=0) { return false; }

        if(r.length()==13) { return true; }
        else { return false; }

	}
	else { return false; }
}

bool letter(string s){
	for(char c: s){
		if(!isalpha(c)&&!isspace(c)) { return false; }
	}

	return true;
}

bool phcheck(string r) {
	int n=0;		
    if (r[0]=='-'||r[0]!='3') {
        cout << "Wrong phone number!!!" << endl;
        return false;                           
    }
    
    for (char c : r) {
        if (!isdigit(c)) { n++; }
    }

    if(n!=0) { return false; }

	if(r.length()==10) { return true; }
	else { return false; }
}


#endif // !_ADMINCHECKS_H