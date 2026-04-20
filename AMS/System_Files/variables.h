#pragma once
#ifndef _VARIABLES_H
#define _VARIABLES_H

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

bool firsttime = true;

int loaded = 0;
int loadeddata = 0;

int sr = 0;
static int ss = 0;
int nw = 30;
int snw = 25;
int matricw = 10;
int interw = 10;
int pw = 10;
int aw = 10;
int cnicw = 15;


int loweragelimit = 18;
int upperagelimit = 24;
int passingmarks = 50;

string applied_fileds = "";
string savemainfiles = "";
string saveddata = "";
stringstream sss;

#endif // !_VARIABLES_H