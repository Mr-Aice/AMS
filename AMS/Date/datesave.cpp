#include <iostream>
int limit[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
using namespace std;
class Date
{
private:				  
	int year, day, month, age; 
public:					  
	Date();			
	void set(int dd, int mm, int yy);
	void getdate();
	int getday();
	int getmonth();
	int getyear();
    Date operator -(Date a);
};
Date::Date() { 	this->year = this->day = this->month = 0; }

void Date::set(int dd, int mm, int yy)
{
	this->day = dd;
	this->month = mm;
	this->year = yy;
}

void Date::getdate() {     cout << "Date of Birth: " << this->day << "/" << this->month << "/" << this->year << endl; }

int Date::getday() {     return this->day; }

int Date::getmonth() {     return this->month; }

int Date::getyear() {     return this->year; }

Date Date::operator-(Date a){
    Date temp;
    temp.year = this->year - a.year;
    temp.month = this->month - a.month;
    temp.day = this->day - a.day;
    if (temp.day < 0){
        if(temp.month <= 0){
            temp.month += 12;
            temp.year -= 1;
        }
        temp.day += limit[temp.month - 1];
        temp.month -= 1;
    }
    if (temp.month < 0){
        temp.month += 12;
        temp.year -= 1;
    }
    return temp;
}

