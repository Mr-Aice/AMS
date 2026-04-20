//Kindly Remove data with comment "Remove Extra Data" It is for illustration purpose only
#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <algorithm>
#include "Date/birthdate.cpp"
#include "System_Files/student.h"
using namespace std;

stdtree* studenttree = new stdtree();

class catnode{
    private:
        student* staddress;
        float merit;
        catnode* left;
        catnode* right;
    public:
        catnode(student* staddress, float merit){
            this->staddress = staddress;
            this->merit = merit;
            left = NULL;
            right = NULL;
        }

        void setleft(catnode* left) {  this->left = left; }

        void setright(catnode* right) {  this->right = right; }

        catnode* getleft() {  return left; }

        catnode* getright() {  return right; }

        student* getstaddress() {  return staddress; }

        float getmerit() {  return merit; }
};


class cattree{
    private:
        catnode* root;
        string emailss = "";
        int startingnumber = 1;
        int count;
        
    public:
        cattree(){ root = NULL; count = 0;}

        int getcount() { return count; }

        void insert(student* staddress, float merit){
            catnode* newcatnode = new catnode(staddress, merit);
            if(root == NULL){ root = newcatnode; }
            else{
                catnode* temp = root;
                while(temp != NULL){
                    if(merit < temp->getmerit()){
                        if(temp->getleft() == NULL){
                            temp->setleft(newcatnode);
                            break;
                        }
                        else{
                            temp = temp->getleft();
                        }
                    }
                    else{
                        if(temp->getright() == NULL){
                            temp->setright(newcatnode);
                            break;
                        }
                        else{
                            temp = temp->getright();
                        }
                    }
                }
            }
            count++;
        }

        student* search(float merit){
            catnode* temp = root;
            while(temp != NULL){
                if(merit == temp->getmerit()){
                    return temp->getstaddress();
                }
                else if(merit < temp->getmerit()){
                    temp = temp->getleft();
                }
                else{
                    temp = temp->getright();
                }
            }
            return NULL;
        }

        void print(){
            sr = 0;
            cout<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------\n";
                            cout<<"**************************************General Merit List********************************************\n";
            cout<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------\n"<<endl;

            genheader();
            print(this->root);
            cout<<left<<setw(5)<<"\n\n----------------------------------------------------------------------------------------------------"<<endl;
            cout<<left<<setw(5)<<"Total Applicants: "<<sr<<endl;
            cout<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------"<<endl;

        }

        void print(catnode* root){
            if(root != NULL){
                print(root->getright());
                cout<<left<<setw(5)<<++sr<<setw(nw)<<root->getstaddress()->getName()<<setw(snw)<<root->getstaddress()->getSO()<<setw(matricw)<<root->getstaddress()->getMatric()<<setw(interw)<<root->getstaddress()->getInter()<<setw(pw)<<root->getstaddress()->getProvince()<<setw(aw)<<root->getmerit()<<endl;
                print(root->getleft());
            }
        }

        void save(string name){

            name = "Saved_data/Sub_files/" + name + ".txt";
            save(this->root, name);
            ofstream catfile;

            catfile.open(name, std::ios::trunc);

            saveddata = sss.str();
            catfile<<saveddata;
            catfile.close();
            saveddata = "";
            sss.str("");
            }

        void save(catnode* root, string name){
            int sr = 0;
            if(root != NULL){
                save(root->getright(), name);
                
            sss<<root->getstaddress()->getCnic()<<","
                <<root->getstaddress()->getSOCnic()<<","
                <<to_string(root->getstaddress()->getAge())<<","
                <<to_string(root->getstaddress()->getTest())<<","
                <<to_string(root->getstaddress()->getMatric())<<","
                <<to_string(root->getstaddress()->getInter())<<","
                <<root->getstaddress()->getInterType()<<","
                <<to_string(root->getstaddress()->getHafiz())<<","
                <<to_string(root->getstaddress()->getMerit())<<","
                <<root->getstaddress()->getName()<<","
                <<root->getstaddress()->getSO()<<","
                <<root->getstaddress()->getEmail()<<","
                <<root->getstaddress()->getProvince()<<","
                <<root->getstaddress()->getCity()<<","
                <<root->getstaddress()->getGender()<<","
                <<root->getstaddress()->getPh()<<","
                <<root->getstaddress()->getBldGrp()<<","
                <<"\n";

                save(root->getleft(), name);
            }
            
            sr = 0;
        }

//******************************GML*****************************************************

        void printgml(string name){
            string nameo = name;
            name = "General_Merit_lists/"+ name + ".txt";
            ofstream catfile(name);

            ss = 0;
            sr = 0;

            catfile<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------\n";
                            catfile<<"**************************************General Merit List********************************************\n";
            catfile<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------\n"<<endl;

            catfile<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------"<<endl;
            catfile<<left<<setw(5)<<"SR#"<<setw(nw)<<"Name"<<setw(snw)<<"Father's Name"<<setw(matricw)<<"SSC"<<setw(interw)<<"HSSC"<<setw(pw)<<"Province"<<setw(aw)<<"Aggregate"<<endl;
            catfile<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------"<<endl;
            catfile.close();
            printgml(name, this->root);
            ofstream catfile2(name, ios::app);
            catfile2<<left<<setw(5)<<"\n\n----------------------------------------------------------------------------------------------------"<<endl;
            catfile2<<left<<setw(5)<<"Total Applicants: "<<ss<<endl;
            catfile2<<left<<setw(5)<<"----------------------------------------------------------------------------------------------------"<<endl;
            catfile2.close();

            MessageBox(NULL, "General Merit List Generated Successfully\nPlease Print the opened file with 80 percent Scaling.", "Print General Merit List", MB_OK | MB_ICONINFORMATION);
            string slipPath = "General_Merit_lists/"+ nameo +  ".txt";
            string command = "notepad " + slipPath;
            system(command.c_str());
        }

        void printgml(string name, catnode* root){
            ofstream catfile(name, ios::app);
            
            if(root != NULL){
                printgml(name, root->getright());
                
                catfile<<left<<setw(5)<<++sr<<setw(nw)<<root->getstaddress()->getName()<<setw(snw)<<root->getstaddress()->getSO()<<setw(matricw)<<root->getstaddress()->getMatric()<<setw(interw)<<root->getstaddress()->getInter()<<setw(pw)<<root->getstaddress()->getProvince()<<setw(aw)<<root->getstaddress()->getMerit()<<endl;

                ss++;

                printgml(name, root->getleft());
            }
        }

//**************************************************************************************

        void print(int s,int strt){
            ss = 0;
            sr = 0;
            startingnumber = strt;
            cout<<left<<setw(5)<<"\n\n------------------------------------------------------------------------------------------------------------------\n";
                            cout<<"****************************************************Merit List****************************************************\n";
            cout<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------\n";


            cout<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------------"<<endl;
            cout<<left<<setw(5)<<"SR#"<<setw(nw)<<"Name"<<setw(snw)<<"Father's Name"<<setw(cnicw)<<"CNIC"<<setw(matricw)<<"SSC"<<setw(interw)<<"HSSC"<<setw(pw)<<"Province"<<setw(aw)<<"Aggregate"<<endl;
            cout<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------------"<<endl;

            print(this->root, s);
            cout<<left<<setw(5)<<"\n\n-----------------------------------------------------------------------------------------------------------------------"<<endl;
            cout<<left<<setw(5)<<"Total Selected Applicants: "<<sr<<endl;
            cout<<left<<setw(5)<<"-----------------------------------------------------------------------------------------------------------------------"<<endl;
        }

        void print(catnode* root, int s){
            if(root != NULL){
                print(root->getright(), s);

                if (startingnumber > 1) { startingnumber--; }
                else if(ss < s){
                    cout<<left<<setw(5)<<++sr<<setw(nw)<<root->getstaddress()->getName()<<setw(snw)<<root->getstaddress()->getSO()<<setw(cnicw)<<root->getstaddress()->getCnic()<<setw(matricw)<<root->getstaddress()->getMatric()<<setw(interw)<<root->getstaddress()->getInter()<<setw(pw)<<root->getstaddress()->getProvince()<<setw(aw)<<root->getstaddress()->getMerit()<<endl;
                    ss++;
                }
                else{
                    return;
                }

                print(root->getleft(), s);
            }
        }

        void printout(string name, int s, int startt){
            string nameo = name;
            ofstream emailfile("Selected_Emails/"+name+".txt");
            emailfile.close();
            string email = "Selected_Emails/"+name+".txt";
            name = "Merit_lists/"+ name + ".txt";
            ofstream catfile(name);
            ss = 0;
            sr = 0;
            catfile<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------\n";
                            catfile<<"****************************************************Merit List****************************************************\n";
            catfile<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------\n";

            catfile<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------"<<endl;
            catfile<<left<<setw(5)<<"SR#"<<setw(nw)<<"Name"<<setw(snw)<<"Father's Name"<<setw(cnicw)<<"CNIC" <<setw(matricw)<<"SSC"<<setw(interw)<<"HSSC"<<setw(pw)<<"Province"<<setw(aw)<<"Aggregate"<<endl;
            catfile<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------"<<endl;
            catfile.close();
            printout(name, this->root, s, startt);
            ofstream catfile2(name, ios::app);
            catfile2<<left<<setw(5)<<"\n\n------------------------------------------------------------------------------------------------------------------"<<endl;
            catfile2<<left<<setw(5)<<"Total Selected Applicants: "<<ss<<endl;
            catfile2<<left<<setw(5)<<"------------------------------------------------------------------------------------------------------------------"<<endl;
            catfile2.close();

            MessageBox(NULL, "Merit List Generated Successfully\nPlease Print the opened file with 70 percent Scaling.", "Print Merit List", MB_OK | MB_ICONINFORMATION);
            string slipPath = "Merit_lists/"+ nameo +  ".txt";
            string command = "notepad " + slipPath;
            system(command.c_str());

            ofstream catfile3(email, ios::in | ios::out);
            catfile3<<emailss;
            emailss = "";
            catfile3.seekp(-1, ios::end);
            catfile3<<" ";
            catfile3.close();
            name += "";
        }

        void printout(string name, catnode* root, int s, int startt){
            ofstream catfile(name, ios::app);
            
            
            if(root != NULL){
                printout(name, root->getright(), s, startt);
                
                if (startt > 0) { startt--; }
                else if(ss < s){
                    catfile<<left<<setw(5)<<++sr<<setw(nw)<<root->getstaddress()->getName()<<setw(snw)<<root->getstaddress()->getSO()<<setw(cnicw)<<root->getstaddress()->getCnic()<<setw(matricw)<<root->getstaddress()->getMatric()<<setw(interw)<<root->getstaddress()->getInter()<<setw(pw)<<root->getstaddress()->getProvince()<<setw(aw)<<root->getstaddress()->getMerit()<<endl;
                    emailss += root->getstaddress()->getEmail() + ",";
                    ss++;
                }
                else{
                    return;
                }

                printout(name, root->getleft(), s, startt);

            }
        }

};

cattree* ito = new cattree();           cattree* itr = new cattree();        cattree* its = new cattree();        cattree* itp = new cattree();
cattree* lawo = new cattree();          cattree* lawr = new cattree();       cattree* laws = new cattree();       cattree* lawp = new cattree();       
cattree* bbao = new cattree();          cattree* bbar = new cattree();       cattree* bbas = new cattree();       cattree* bbap = new cattree();       
cattree* commerceo = new cattree();     cattree* commercer = new cattree();  cattree* commerces = new cattree();  cattree* commercep = new cattree();       
cattree* englisho = new cattree();      cattree* englishr = new cattree();   cattree* englishs = new cattree();   cattree* englishp = new cattree();

class tnode{
    private:
        string key;
        float merit;
        student* staddressmain;
        tnode* left;
        tnode* right;
    public:
        tnode(string key, float merit, student* staddressmain){
            this->key = key;
            this->staddressmain = staddressmain;
            this->merit = merit;
            this->left = NULL;
            this->right = NULL;
        }

        void setmerit(float merit) { this->merit = merit; }

        void setLeft(tnode* left) { this->left = left; }

        void setRight(tnode* right) { this->right = right; }

        float getmerit() { return this->merit; }

        string getKey() { return this->key; }

        tnode* getLeft() { return this->left; }

        tnode* getRight() { return this->right; }

        student* getstaddressmain() { return this->staddressmain; }
};

class dtree{
    private:
        tnode* root;
        int count;
    public:
        dtree() { this->root = NULL; count = 0; }  

        void insert(string key, float merit, student* staddressmain){
            tnode* newNode = new tnode(key, merit, staddressmain);

            if(this->root == NULL) { this->root = newNode; }
            else{
                tnode* temp = this->root;
                while(temp != NULL){ 
                    if(key.compare(temp->getKey()) == 0){
                        cout<<"\n\n*****************CNIC already exists*****************\n\tCNIC: "<<key<<"\tMerit:"<<merit<<endl<<endl;
                        break;
                    }
                    else if(key.compare(temp->getKey()) < 0){
                                if(temp->getLeft() == NULL) { temp->setLeft(newNode); break; }
                                else { temp = temp->getLeft(); }
                    }
                    else{
                                if(temp->getRight() == NULL) { temp->setRight(newNode); break; }
                                else { temp = temp->getRight(); }
                    }
                }
            }
            count++;
        }

        int getcount() { return count; }

		float getmerit(string key){
			tnode* temp = this->root;
            while(temp != NULL){
                if(key.compare(temp->getKey()) == 0) { return temp->getmerit(); }
                else if(key.compare(temp->getKey()) < 0) { temp = temp->getLeft(); }
                else { temp = temp->getRight(); }
            }
            return 0.0;
		}

        void print(){ print(this->root); }

        void print(tnode* root){
            if(root != NULL){
                print(root->getLeft());
                cout <<"CNIC: "<< root->getKey() <<endl<< "Merit: " << root->getmerit() << endl<<endl<<endl;
                print(root->getRight());
            }
        }

        void search(string key){
            tnode* temp = this->root;

            while(temp != NULL){
                if(key.compare(temp->getKey()) == 0) { cout<<"CNIC: "<<temp->getKey()<<endl<<"Merit: "<<temp->getmerit()<<endl; break; }
                else if(key.compare(temp->getKey()) < 0) { temp = temp->getLeft(); }
                else { temp = temp->getRight(); }
            }

            if(temp == NULL) { cout<<"Not Found"<<endl; }
        };

        student* getnodeaddress(string key){
            tnode* temp = this->root;

            while(temp != NULL){
                if(key.compare(temp->getKey()) == 0) { return temp->getstaddressmain(); }
                else if(key.compare(temp->getKey()) < 0) { temp = temp->getLeft(); }
                else { temp = temp->getRight(); }
            }

            return NULL;
        };

		bool find(string key){
            tnode* temp = this->root;

            while(temp != NULL){
                if(key.compare(temp->getKey()) == 0) { return true; }
                else if(key.compare(temp->getKey()) < 0) { temp = temp->getLeft(); }
                else { temp = temp->getRight(); }
            }

            return false;
        };
        
};

dtree* cnic_merit = new dtree();

void loadFromMainFile(){
    if(loaded == 1) { return; }

        string namee = "Saved_data/AllApplicantData.txt";
        ifstream catfile(namee);
        if (!catfile) { cout << "Unable to open file"; return; }

            int i = 0, age, test, matric, inter, x, hafiz;
            float merit;
            string line, token = "", cnic, s_o_cnic, inter_type, name, s_o, email, province, city, gender, ph, bld_grp, appliedcategory = "";

            student* ptr;
            
            while (getline(catfile, line)) {
                bool already = false;
                i = 0;

                for (char ij: line){
                    if(ij == ','){
                        switch(i){
                                case 0:
                                    cnic = token;
                                    if(cnic_merit->find(cnic)){
                                        ptr = cnic_merit->getnodeaddress(cnic);
                                        already = true;
                                        cnic = "";
                                        token = "";
                                        goto kite;
                                        break;
                                    }

                                    token = ""; i++; break;
                                case 1:
                                    s_o_cnic = token;
                                    token = ""; i++; break;
                                case 2:
                                    age = stoi(token);
                                    token = ""; i++; break;
                                case 3:
                                    test = stoi(token);
                                    token = ""; i++; break;
                                case 4:
                                    matric = stoi(token);
                                    token = ""; i++; break;
                                case 5:
                                    inter = stoi(token); 
                                    token = ""; i++; break;
                                case 6:
                                    inter_type = token;
                                    token = ""; i++; break;
                                case 7:
                                    hafiz = stoi(token);
                                    token = ""; i++; break;
                                case 8:
                                    merit = stof(token);
                                    token = ""; i++; break;
                                case 9:
                                    name = token;
                                    token = ""; i++; break;
                                case 10:
                                    s_o = token;
                                    token = ""; i++; break;
                                case 11:
                                    email = token;
                                    token = ""; i++; break;
                                case 12:
                                    province = token;
                                    token = ""; i++; break;
                                case 13:
                                    city = token;
                                    token = ""; i++; break;
                                case 14:
                                    gender = token;
                                    token = ""; i++; break;
                                case 15:
                                    ph = token;
                                    token = ""; i++; break;
                                case 16:
                                    bld_grp = token;
                                    token = ""; i++; break;
                                
                                case 17:
                                    appliedcategory += token;
                                    appliedcategory += ",";
                                    token = ""; break;
                                default:
                                    break;
                                }
                    }
                    else { token = token + ij; }
                }

    kite:

            if(already == false){
            student stnode(cnic,s_o_cnic,   age,   test,matric,inter,   inter_type,   hafiz,   merit,   name,s_o,email,province,city,gender,ph,bld_grp);

            ptr = studenttree->insert(stnode, stnode.getMerit());

            ptr->setAppliedFields(appliedcategory);
            cnic_merit->insert(cnic, stnode.getMerit(), ptr);

            string tt = "";

            for (char l : appliedcategory){
                    if(l == ','){
                            if(tt == "ito") { ito->insert(ptr, stnode.getMerit()); }
                            else if(tt == "itr") { itr->insert(ptr, stnode.getMerit()); }
                            else if(tt == "its") { its->insert(ptr, stnode.getMerit()); }
                            else if(tt == "its") { itp->insert(ptr, stnode.getMerit()); }
                            else if(tt == "lawo") { lawo->insert(ptr, stnode.getMerit()); }
                            else if(tt == "lawr") { lawr->insert(ptr, stnode.getMerit()); }
                            else if(tt == "laws") { laws->insert(ptr, stnode.getMerit()); }
                            else if(tt == "lawp") { lawp->insert(ptr, stnode.getMerit()); }
                            else if(tt == "bbao") { bbao->insert(ptr, stnode.getMerit()); }
                            else if(tt == "bbar") { bbar->insert(ptr, stnode.getMerit()); }
                            else if(tt == "bbas") { bbas->insert(ptr, stnode.getMerit()); }
                            else if(tt == "bbap") { bbap->insert(ptr, stnode.getMerit()); }
                        
                            else if(tt == "commerceo") { commerceo->insert(ptr, stnode.getMerit()); }
                            else if(tt == "commercer") { commercer->insert(ptr, stnode.getMerit()); }
                            else if(tt == "commerces") { commerces->insert(ptr, stnode.getMerit()); }
                            else if(tt == "commercep") { commercep->insert(ptr, stnode.getMerit()); }
                        
                            else if(tt == "englisho") { englisho->insert(ptr, stnode.getMerit()); }
                            else if(tt == "englishr") { englishr->insert(ptr, stnode.getMerit()); }
                            else if(tt == "englishs") { englishs->insert(ptr, stnode.getMerit()); }
                            else if(tt == "englishp") { englishp->insert(ptr, stnode.getMerit()); }

                            tt= "";
                    }
                    else { tt = tt + l; }

            }
            appliedcategory = "";
                    }

    }
    cout<<"loaded from main file\n";
    
    loaded = 1;
}

void load(string namee, string temp, string tempc){
    string ttt = namee + ",";

    namee = "Saved_data/Sub_files/" + namee + ".txt";
    ifstream catfile(namee);
    if (!catfile) { cout << "Unable to open "<<namee<<endl; return; }
    
    int i = 0, age, hafiz, test, matric, inter, x;
    float merit;

    string line,  token = "",  cnic, s_o_cnic,  inter_type,  name, s_o, email, province, city, gender, ph, bld_grp,  appliedcategory = "";

    student* ptr;
        
        while (getline(catfile, line)) {
            bool already = false;
            i = 0;
            for (char ij: line){
                if(ij == ','){
                    switch(i){
                        case 0:
                            cnic = token;
                            if(cnic_merit->find(cnic)){
                                ptr = cnic_merit->getnodeaddress(cnic);
                                already = true;
                                cnic = "";
                                token = "";
                                goto kite;
                                break;
                }

                            token = ""; i++; break;
                        case 1:
                            s_o_cnic = token;
                            token = ""; i++; break;
                        case 2:
                            age = stoi(token);
                            token = ""; i++; break;
                        case 3:
                            test = stoi(token);
                            token = ""; i++; break;
                        case 4:
                            matric = stoi(token);
                            token = ""; i++; break;
                        case 5:
                            inter = stoi(token);
                            token = ""; i++; break;
                        case 6:
                            inter_type = token;
                            token = ""; i++; break;
                        case 7:
                            hafiz = stoi(token);
                            token = ""; i++; break;
                        case 8:
                            merit = stof(token);
                            token = ""; i++; break;
                        case 9:
                            name = token;
                            token = ""; i++; break;
                        case 10:
                            s_o = token;
                            token = ""; i++; break;
                        case 11:
                            email = token;
                            token = ""; i++; break;
                        case 12:
                            province = token;
                            token = ""; i++; break;
                        case 13:
                            city = token;
                            token = ""; i++; break;
                        case 14:
                            gender = token;
                            token = ""; i++; break;
                        case 15:
                            ph = token;
                            token = ""; i++; break;
                        case 16:
                            bld_grp = token;
                            token = ""; i++; break;
                        default:
                            break;
                        }
                }
                else{ token = token + ij; }
            }

kite:

        if(already == false){
        student stnode(cnic,s_o_cnic,   age,   test,matric,inter,   inter_type,   hafiz,   merit,   name,s_o,email,province,city,gender,ph,bld_grp);
        ptr = studenttree->insert(stnode, stnode.getMerit());

        ptr->setAppliedFields(appliedcategory);
        cnic_merit->insert(cnic, stnode.getMerit(), ptr);

            if(temp == "IT"){
                        if(tempc == "open") { ito->insert(ptr, stnode.getMerit()); }
                        else if(tempc == "reserved") { itr->insert(ptr, stnode.getMerit()); }
                        else if(tempc == "sports") { its->insert(ptr, stnode.getMerit()); }
                        else if(tempc == "province") { itp->insert(ptr, stnode.getMerit()); }
            }
            else if(temp == "Law"){
                            if(tempc == "open") { lawo->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "reserved") { lawr->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "sports") { laws->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "province") { lawp->insert(ptr, stnode.getMerit()); }
            }
            else if(temp == "BBA"){
                            if(tempc == "open") { bbao->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "reserved") { bbar->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "sports") { bbas->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "province") { bbap->insert(ptr, stnode.getMerit()); }
            }
            else if(temp == "Commerce"){
                            if(tempc == "open") { commerceo->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "reserved") { commercer->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "sports") { commerces->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "province") { commercep->insert(ptr, stnode.getMerit()); }
            }
            else if(temp == "English"){
                            if(tempc == "open") { englisho->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "reserved") { englishr->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "sports") { englishs->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "province") { englishp->insert(ptr, stnode.getMerit()); }
                        }

                }
        
        ptr->setAppliedFieldsextend(ttt);

}

}

void loadSubFiles(){
    if (loaded == 1) { return; }

    load("ito", "IT","open");             load("itr", "IT", "reserved");             load("its", "IT", "sports");             load("itp", "IT", "province"); 
    load("lawo", "Law","open");           load("lawr", "Law", "reserved");           load("laws", "Law", "sports");           load("lawp", "Law", "province");
    load("bbao", "BBA","open");           load("bbar", "BBA", "reserved");           load("bbas", "BBA", "sports");           load("bbap", "BBA", "province");
    load("commerceo", "Commerce","open"); load("commercer", "Commerce", "reserved"); load("commerces", "Commerce", "sports"); load("commercep", "Commerce", "province");
    load("englisho", "English","open");   load("englishr", "English", "reserved");   load("englishs", "English", "sports");   load("englishp", "English", "province");
    cout<<"loaded from sub files\n";
    loaded = 1;

}

void saveToMainFile(){
    studenttree->save();
}

void saveToSubFiles(){
    ito->save("ito");               itr->save("itr");              its->save("its");               itp->save("itp"); 
    lawo->save("lawo");             lawr->save("lawr");            laws->save("laws");             lawp->save("lawp");
    bbao->save("bbao");             bbar->save("bbar");            bbas->save("bbas");             bbap->save("bbap");
    commerceo->save("commerceo");   commercer->save("commercer");  commerces->save("commerces");   commercep->save("commercep");
    englisho->save("englisho");     englishs->save("englishr");     englishr->save("englishs");    englishp->save("englishp");

}

void dltcats(){
    delete ito;          delete itr;          delete its;          delete itp;
    delete lawo;         delete lawr;         delete laws;         delete lawp;          
    delete bbao;         delete bbar;         delete bbas;         delete bbap;          
    delete commerceo;    delete commercer;    delete commerces;    delete commercep;          
    delete englisho;     delete englishr;     delete englishs;     delete englishp;

    delete studenttree;  delete cnic_merit;
}


void exiting_save(){
    loadFromMainFile(); 
    loadSubFiles(); 
    saveToMainFile(); 
    saveToSubFiles();
    dltcats();
}

float meritt(int matric,int inter,int test,int hafiz,int late){
	float a ,b ,merit;
    int hfm = 0;
    if (hafiz == 1){ hfm = 10; }

    a=((((0.25*matric)+inter)*75)+hfm)/((0.25*1100)+1100);
	b=(test*25)/100;
	merit=a+b;

    merit = merit - (late * 2);

	return merit;
}

Date closingDate;

student studentdata(Date closingDate) {
    cout<<"\n\n\n<..........Student's Information..........>"<<endl;

    int test, matric, inter, x, hafiz, late;
    float merit;
    string cnic;
    string s_o_cnic;
    string inter_type;

cniclabel:
		cout << "\nEnter Candidate's CNIC: ";
		cin >> cnic;

		if (!cniccheck(cnic)) {
            MessageBox(NULL, "Invalid input\n Enter the Valid CNIC or contact admission office", "Input error", MB_OK | MB_ICONINFORMATION);
			goto cniclabel;
		}

		else if (cnic_merit->find(cnic)) { 
            cout<<"\n\n*****************CNIC already exists*****************\n\tCNIC: "<<cnic<<"\tMerit: "<<cnic_merit->getmerit(cnic)<< endl<<endl<<endl;
			goto cniclabel;
			}

cccd:
		cout << "Enter Father's CNIC: ";
		cin >> s_o_cnic;

		if (!cniccheck(s_o_cnic)) {
			MessageBox(NULL, "Invalid input\n Enter the Valid CNIC.", "Input error", MB_OK | MB_ICONINFORMATION);
			goto cccd;
		}

		else if (cnic_merit->find(s_o_cnic)) {
			cout<<"\n\n*****************CNIC already exists*****************\n\tCNIC: "<<s_o_cnic<<"\tMerit: "<<cnic_merit->getmerit(s_o_cnic)<< endl<<endl<<endl;
			goto cccd;
			}
		else if(s_o_cnic==cnic){
			MessageBox(NULL, "Invalid input\nCNIC already exist.", "Input error", MB_OK | MB_ICONINFORMATION);
			goto cccd;
		}

dob:
        Date bDate = DOB(closingDate);
        Date ageindate = closingDate - bDate;
        int age = ageindate.getyear();

        if (age < loweragelimit || age > upperagelimit){
            int result = MessageBox(NULL, "You do not meet age requirement.\n Press Try Again to re-enter Date of birth\n OR\n Continue to enter other student data.", "Age Error", MB_CANCELTRYCONTINUE | MB_ICONEXCLAMATION);
            if (result == IDCANCEL) {  } 
            else if (result == IDTRYAGAIN) { goto dob; } 
            else if (result == IDCONTINUE) { goto cniclabel; }

            goto dob;
        }

t:
		cout << "\nEnter Test Marks: ";
		cin >> test;

		if (test < passingmarks || test > 100) {
            int result = MessageBox(NULL, "As per Test Marks, your are NOT eligible to apply.\n Press Try Again to re-enter Test Marks\n OR\n Continue to enter other student data.", "Requirement Error", MB_CANCELTRYCONTINUE | MB_ICONEXCLAMATION);
            if (result == IDCANCEL) {  } 
            else if (result == IDTRYAGAIN) { goto t; } 
            else if (result == IDCONTINUE) { goto cniclabel; }

            goto t;
        }

mmmm:
		cout << "Enter Matric Marks: ";
		cin >> matric;

		if (matric < 363 || matric > 1100) {
            int result = MessageBox(NULL, "As per your Marks, your are NOT eligible to apply.\n Press Try Again to re-enter Matric Marks\n OR\n Continue to enter other student data.", "Requirement Error", MB_CANCELTRYCONTINUE | MB_ICONEXCLAMATION);
            if (result == IDCANCEL) { }
            else if (result == IDTRYAGAIN) { goto mmmm; }
            else if (result == IDCONTINUE) { goto cniclabel; }
            
            goto mmmm;
		}

mmm:
		cout << "Enter Intermediate Marks: ";
        cin >> inter;

		if (inter < 363 || inter > 1100) {
            int result = MessageBox(NULL, "As per your Marks, your are NOT eligible to apply.\n Press Try Again to re-enter Matric Marks\n OR\n Continue to enter other student data.", "Requirement Error", MB_CANCELTRYCONTINUE | MB_ICONEXCLAMATION);
            if (result == IDCANCEL) {  }
            else if (result == IDTRYAGAIN) { goto mmm; }
            else if (result == IDCONTINUE) { goto cniclabel; }

            goto mmm;
		}

hfz:
		cout << "\nAre you Hafiz? Press: \n1 for Yes\n2 for No\n";
		cin >> hafiz;

		if (hafiz != 1 && hafiz != 2) {
			MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\n 1 or 2.", "Input error", MB_OK | MB_ICONINFORMATION);
			goto hfz;
		}

late:
		cout << "\nEnter Gap Years: ";
		cin >> late;

		if (late >= 4){
            int result = MessageBox(NULL, "As per the years you've missed, You are not eligible.\n Press Try Again to re-enter number of years\n OR\n Continue to enter other student data.", "GAP Years Exceeded Limit", MB_CANCELTRYCONTINUE | MB_ICONEXCLAMATION);
            if (result == IDCANCEL) {  }
            else if (result == IDTRYAGAIN) { goto late;  }
            else if (result == IDCONTINUE) { goto cniclabel;  }

            goto late;
        }

intr:
		cout << "\nWhich field did you study in Intermediate?\nPress: \n\n1 for FSc Pre Medical\n2 for FSc Pre Engineering\n3 for ICS Physics\n4 for ICS Statistics\n5 for I.Com\n\nYour Answer: ";
		cin >> x;

		switch (x){
            case 1:
                inter_type = "FSc Pre Medical";
                break;
            case 2:
                inter_type = "FSc Pre Engineering";
                break;
            case 3:
                inter_type = "ICS Physics";
                break;
            case 4:
                inter_type = "ICS Statistics";
                break;
            case 5:
                inter_type = "I.Com";
                break;
            default:
                MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\n from 1 to 5.", "Input error", MB_OK | MB_ICONINFORMATION);
                goto intr;
		}

		merit = meritt(matric, inter, test, hafiz, late);

		if (merit < 60){
            int result = MessageBox(NULL, "You are not eligible.\nYour merit is less than required to apply.\n Press Continue to marks\n OR\n Continue to enter other student data.", "Age Error", MB_CANCELTRYCONTINUE | MB_ICONEXCLAMATION);
            if (result == IDCANCEL) {  }
            else if (result == IDTRYAGAIN) { goto t;  }
            else if (result == IDCONTINUE) { goto cniclabel;  }

            goto t;
        }
	
    string name, s_o, email, province, city, gender, ph, bld_grp;
    int bg;
nm:
		cout << "\n\nEnter Candidate Name: ";
		getline(cin >> ws, name);

		if (!letter(name)) {
			MessageBox(NULL, "Invalid input\n Enter the valid Candidate Name\nUse only Alphabets.", "Input error", MB_OK | MB_ICONINFORMATION);

            goto nm;
		}

		transform(name.begin(), name.end(), name.begin(), ::toupper);

fm:
		cout << "Enter Father Name: ";
		getline(cin, s_o);

        if (!letter(s_o)) {
			MessageBox(NULL, "Invalid input\n Enter the valid Father Name\nUse only Alphabets.", "Input error", MB_OK | MB_ICONINFORMATION);
			
            goto fm;
		}

		transform(s_o.begin(), s_o.end(), s_o.begin(), ::toupper);



bgg:
		cout << "\nEnter Blood Group. \nPress:\n\n1 for A+\n2 for A-\n3 for B+\n4 for B-\n5 for O+\n6 for O-\n7 for AB+\n8 for AB-\n\n\nYour Choice: ";
		cin >> bg;

		switch (bg) {
            case 1: bld_grp = "A+"; break;
            case 2: bld_grp = "A-"; break;
            case 3: bld_grp = "B+"; break;
            case 4: bld_grp = "B-"; break;
            case 5: bld_grp = "O+"; break;
            case 6: bld_grp = "O-"; break;
            case 7: bld_grp = "AB+"; break;
            case 8: bld_grp = "AB-"; break;
            default:
                MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\nFrom 1 to 8 ", "Input error", MB_OK | MB_ICONINFORMATION);

                goto bgg;
		}

pro:
        cout << "\nFrom which Province you belong?";
		cout << "\n\nPress: \n\n1 for Punjab\n2 for Sindh\n3 for Balochistan\n4 for KPK\n5 for Gilgit\n\nYour Answer: ";
		cin >> x;

		switch (x) {
            case 1: province = "PUNJAB"; break;
            case 2: province = "SINDH"; break;
            case 3: province = "BALOCHISTAN"; break;
            case 4: province = "KPK"; break;
            case 5: province = "GILGIT"; break;
            default:
                MessageBox(NULL, "Invalid input\n Enter the valid Choice\nFrom 1 to 5", "Input error", MB_OK | MB_ICONINFORMATION);

                goto pro;
		}
fmm:
		cout << "\n\nEnter City: ";
		getline(cin >> ws, city);

		if (!letter(city)) {
			MessageBox(NULL, "Invalid input\n Enter the valid City Name\nUse only Alphabets.", "Input error", MB_OK | MB_ICONINFORMATION);

            goto fmm;
		}

		transform(city.begin(), city.end(), city.begin(), ::toupper);

gndr:
		cout << "\n\nPress:\n\n'M' for Male\n'F' for Female\n'O' for Other\n\nYour Choice: ";
		getline(cin >> ws, gender);

		if (gender != "M" && gender != "m" && gender != "F" && gender != "f" && gender != "O" && gender != "o") {
			MessageBox(NULL, "Invalid input\n Enter the valid Gender.", "Input error", MB_OK | MB_ICONINFORMATION);

            goto gndr;
		}

        if(gender == "m"){ gender = "M"; }
        else if(gender == "f"){ gender = "F"; }
        else if(gender == "o"){ gender = "O"; }

ccce: 
		cout << "\n\nEnter phone number (3xxxxxxxxx): ";
		cin >> ph;

		if (!phcheck(ph)) {
			MessageBox(NULL, "Invalid input\n Enter the Valid Phone Number.\nMust start from 3.", "Input error", MB_OK | MB_ICONINFORMATION);

            goto ccce;
		}


		cout << "\n\n\nEnter username or localpart of email: \nUse email from one of the following\n\n\nGmail (___@gmail.com)\nHotmail (___@hotmail.com)\nYahoo (___@yahoo.com)\niCloud (___@icloud.com)\n\n\n\nEnter Username: ";
		getline(cin >> ws, email);

		int n;
eee:
		cout << "\n\nWhich type of email are you using? Press: \n";
		cout << "1 for Gmail\n2 for Hotmail\n3 for Yahoo\n4 for iCloud\n\nYour Choice: ";
		cin >> n;

		switch (n) {
            case 1: email += "@gmail.com"; break;
            case 2: email += "@hotmail.com"; break;
            case 3: email += "@yahoomail.com"; break;
            case 4: email += "@icloud.com"; break;
            default:
                MessageBox(NULL, "Invalid input\n Enter the Valid Choice\nFrom 1 to 4.", "Input error", MB_OK | MB_ICONINFORMATION); 

                goto eee;
		}

        cout<<left<<"\n\n\n<..........Student's Information..........>\n"
                            <<setw(20)<< "Applicant's CNIC: " << cnic
                            <<setw(20)<< "\n\nApplicant's Name: " <<" "<< name
                            <<setw(20)<< "\nFather's Name: " << s_o
                            <<setw(20)<< "\nFather's CNIC: " << s_o_cnic
                            <<setw(20)<< "\nAge: " << age
                            <<setw(20)<< "\nGender: " << gender
                            <<setw(20)<< "\nBlooad Group: " << bld_grp
                            <<setw(20)<< "\n\nProvince: " << province
                            <<setw(20)<< "\nCity: " << city
                            <<setw(20)<< "\n\nEmail: " << email
                            <<setw(20)<< "\nPh: " << ph
                            <<setw(20)<< "\n\nTest Marks: " <<" "<< test
                            <<setw(20)<< "\nSSC Marks: " << matric
                            <<setw(20)<< "\nHSSC Marks: " << inter
                            <<setw(20)<< "\nHSSC Type: " << inter_type
                            <<setw(20)<< "\nHafiz: " << hafiz<<"\n\n"
                            <<setw(20)<< "\nAggregate: " << merit
                            <<"\n\n------------------------------------------------------------\n";

lovelystart:
        int retype;
        cout<<"\n\n\nPress:\n\n1 to Confirm\n2 to Re-enter from Name\n3 to Re-enter from Start.\n\nYour Answer: ";
        cin>>retype;

        if(retype == 2) { goto nm; }
        else if(retype == 3) { goto cniclabel; }
        else if(retype != 1){
            MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\nFrom 1 to 3 ", "Input error", MB_OK | MB_ICONINFORMATION);

            goto lovelystart;
        }

    student st(cnic,s_o_cnic, age, test,matric,inter, inter_type, hafiz, merit, name,s_o,email,province,city,gender,ph,bld_grp);

        return st;
}

void printslip(student* ptr,string applied_fileds){
    string name = "Applicants_Slips/"+ptr->getCnic() +  ".txt";
    ofstream catfile(name);

        catfile <<left<< "------------------------------------------------------------\n"
                << "**********************Applicant's Slip**********************\n"
                << "------------------------------------------------------------\n"
                <<setw(20)<< "Applicant's CNIC: " << ptr->getCnic()
                <<setw(20)<< "\n\nApplicant's Name: " <<" "<< (ptr->getName())
                <<setw(20)<< "\nFather's Name: " << (ptr->getSO())
                <<setw(20)<< "\nFather's CNIC: " << ptr->getSOCnic()
                <<setw(20)<< "\nAge: " << to_string(ptr->getAge())
                <<setw(20)<< "\nGender: " << (ptr->getGender())
                <<setw(20)<< "\nBlooad Group: " << (ptr->getBldGrp())
                <<setw(20)<< "\n\nProvince: " << (ptr->getProvince())
                <<setw(20)<< "\nCity: " << (ptr->getCity())
                <<setw(20)<< "\n\nEmail: " << (ptr->getEmail())
                <<setw(20)<< "\nPh: " << (ptr->getPh())
                <<setw(20)<< "\n\nTest Marks: " <<" "<< to_string(ptr->getTest())
                <<setw(20)<< "\nSSC Marks: " << to_string(ptr->getMatric())
                <<setw(20)<< "\nHSSC Marks: " << to_string(ptr->getInter())
                <<setw(20)<< "\nHSSC Type: " << (ptr->getInterType())
                <<setw(20)<< "\nHafiz: " << (ptr->isHafiz())<<"\n\n"
                <<setw(20)<< "\nAggregate: " << to_string(ptr->getMerit())
                <<"\n------------------------------------------------------------\n"
                <<"\n\nApplied To: \n"
                <<"------------------------------------------------------------\n"
                <<"Department      Applied Category "
                <<"\n------------------------------------------------------------\n"
                << applied_fileds<<"\n\n";

    applied_fileds = "";
    catfile.close();
}

void temp_cat(string temp, string tempc){
    if(temp == "Commerce"){
        applied_fileds += (temp +"\t" + tempc + "\n");
        return;
    }

    applied_fileds += (temp +"\t\t" + tempc + "\n");
};

void deptslt(student* ptr,student stnode){
dep:
        double x;
        string y = "";
        string extrast = "", dept = "", category = "", temp = "", tempc = ""; 

        cout << "Press:\n1 for IT \n2 for Law\n3 for BBA\n4 for Commerce\n5 for English \n6 for Multiple Departments\n\nYour Answer: ";
        cin >> y;
            if (y != "1" || y != "2" || y != "3" || y != "4" || y != "5" || y != "6") {
                MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\nFrom 1 to 6 ", "Input error", MB_OK | MB_ICONINFORMATION);

                goto dep;
            }
            if(y == "6"){
                cout<<"Enter the department numbers you want to apply for: \n(i.e; 13 for IT and BBA)\n\nYour Answer: ";
                cin>>extrast;
                cout<<"\n\n\n";
            }
            else { extrast = y; }

            sort(extrast.begin(), extrast.end());
            extrast.erase(unique(extrast.begin(), extrast.end()), extrast.end());

            for(char i : extrast){
                switch(i){
                    case '1': dept = "IT,"; break;
                    case '2': dept += "Law,"; break;
                    case '3': dept += "BBA,"; break;
                    case '4': dept += "Commerce,"; break;
                    case '5': dept += "English,"; break;
                    default:
                        MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\nFrom 1 to 5 ", "Input error", MB_OK | MB_ICONINFORMATION);

                        goto dep;
                }

            }

            int deptcheck = 0;

            for(char i : dept){
                if(i == ','){
                    cout<<"Select the apply category for "<<temp<<" Department."<<endl;
                    mer:
                    y = "";
                    extrast = "";
                    cout << "1 for Open Merit\n2 for Reserved Quota\n3 for Sports Man\n4 for Out of Province\n5 for Multiple categories.\n\nYour Answer: ";
                    cin>>y;

                    if (y != "1" || y != "2" || y != "3" || y != "4" || y != "5") {
                        MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\nFrom 1 to 5 ", "Input error", MB_OK | MB_ICONINFORMATION);

                        goto mer;
                    }

                    if(y == "5"){
                        category = "";
                        cout<<"\n\nEnter the category numbers you want to apply for: \n(i.e; 13 for Open and Sports)\n\nYour Answer: ";
                        cin>>extrast;
                    }
                    else {extrast = y; }

                    sort(extrast.begin(), extrast.end());
                    extrast.erase(unique(extrast.begin(), extrast.end()), extrast.end());

                    for(char i : extrast){
                switch(i){
                    case '1': category += "Open,"; break;
                    case '2': category += "Reserved,"; break;
                    case '3': category += "Sports,"; break;
                    case '4': category += "Province,"; break;
                    default:
                        MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\nFrom 1 to 4 ", "Input error", MB_OK | MB_ICONINFORMATION);

                        goto mer;
                }
                    }

                string tempc;
                cout<<"\nFor "<<temp<<" Department, You've selected the following categories: \n"<<endl;

                for(char i : category){
                    if(i == ','){ cout<<tempc<<endl; tempc = ""; }
                    else{ tempc += i; }
                }
                dnn:
                cout<<"\n\nPress:\n1 to confirm\n2 to change category\n3 to re-select the department(s)\n\nYour Answer: ";
                cin>>x;
                cout<<"\n\n\n";

                if(x == 1){ }
                else if(x == 2){ category = ""; goto mer; }
                else if(x == 3){ goto dep; }
                else{
                    MessageBox(NULL, "Invalid input\n Enter the Valid Choice.\nFrom 1 to 3 ", "Input error", MB_OK | MB_ICONINFORMATION);

                    goto dnn;
                }

                tempc = "";

                for(char i : category){
                    if(i == ','){
                        temp_cat(temp, tempc);

                        if(temp == "IT"){
                            if(tempc == "Open") { savemainfiles += "ito,"; ito->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Reserved") { savemainfiles += "itr,"; itr->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Sports") { savemainfiles += "its,"; its->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Province") { savemainfiles += "itp,"; itp->insert(ptr, stnode.getMerit()); }
                        }
                        else if(temp == "Law"){
                            if(tempc == "Open") { savemainfiles += "lawo," ; lawo->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Reserved") { savemainfiles += "lawr," ; lawr->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Sports") { savemainfiles += "laws," ; laws->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Province") { savemainfiles += "lawp," ; lawp->insert(ptr, stnode.getMerit()); }
                        }
                        else if(temp == "BBA"){
                            if(tempc == "Open") { savemainfiles += "bbao," ; bbao->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Reserved") { savemainfiles += "bbar," ; bbar->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Sports") { savemainfiles += "bbas," ; bbas->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Province") { savemainfiles += "bbap," ; bbap->insert(ptr, stnode.getMerit()); }
                        }
                        else if(temp == "Commerce"){
                            if(tempc == "Open") { savemainfiles += "commerceo," ; commerceo->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Reserved") { savemainfiles += "commercer," ; commercer->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Sports") { savemainfiles += "commerces," ; commerces->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Province") { savemainfiles += "commercep," ; commercep->insert(ptr, stnode.getMerit()); }
                        }
                        else if(temp == "English"){
                            if(tempc == "Open") { savemainfiles += "englisho," ; englisho->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Reserved") { savemainfiles += "englishr," ; englishr->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Sports") { savemainfiles += "englishs," ; englishs->insert(ptr, stnode.getMerit()); }
                            else if(tempc == "Province") { savemainfiles += "englishp," ; englishp->insert(ptr, stnode.getMerit()); }
                        }

                        tempc = "";
                    }
                    else{ tempc += i; }

                }

                temp = "";
//Remove Extra Data
            cout<<"\n\n*****************Successfully Applied to fields*****************\n\nNote: No Multiple copies of Student Data is generated.\n\nAll selected categories points to same Student Node with address "<<ptr<<" to get Student Data.\n\n"<<endl;
                }
                else { temp += i; category = ""; } 

            }

            printslip(ptr, applied_fileds);

            applied_fileds = "";

            MessageBox(NULL, "Applied Successfully\nPrint the file that open after this prompt.", "Print Applicant Slip", MB_OK | MB_ICONINFORMATION);
            string slipPath = "Applicants_Slips/"+ptr->getCnic() +  ".txt";
            string command = "notepad " + slipPath;
            system(command.c_str());
};


student stnode;

int main(){
    
    string username, password;

    admin Admin1("mraice", "123");
    admin Admin2("mrmavia", "123");

    int admin = 0;
    int l = 0;

    cout<<"\n\n************************Welcome To University Admission System************************\n\n\n";

strt:
    cout<<"Press:\n1 to go to Pre-Admission.\n2 to go to Post-Admission.\n3 to Exit\n\nYour Answer: ";
    cin>>l;
    if(l == 1){
    l = 0;
preadmin:
    cout<<"************************Welcome to Pre-Admission Admin Console************************\n\nEnter The Admission Manager's data to login.\n"<<endl;

    cout<<"Enter username: ";
    cin>>username;
    cout<<"Enter password: ";
    cin>>password;
    if(Admin1.login(username, password)){
        cout<<"\n\n************************Welcome Admin************************\n\n"<<endl;
      
    //***********************************************Admin 1 Work*******************************************************
    if(firsttime == true){
        firsttime = false;
    closingDate = setdate(); // Renamed the variable to closingDate

agelimit:
    cout<<"Enter lower age limit: ";
    cin>>loweragelimit;
    cout<<"Enter upper age limit: ";
    cin>>upperagelimit;
    if(loweragelimit>upperagelimit || loweragelimit<15 || loweragelimit>30){
        cout<<"Please retry entering a subtle age limit"<<endl;
        goto agelimit;
    }

passingmarks:

    cout<<"Enter passing marks: ";
    cin>>passingmarks;
    if(passingmarks>100 || passingmarks<0){
        cout<<"Please retry entering a subtle passing marks"<<endl;
        goto passingmarks;
    }

    
}
    }
    else{
        cout<<"Wrong username or password\n\n"<<endl;
        goto strt;
    }

addData:
    int ans = 0;
    cout<<"\n\n\nPress:\n1 to Add Student(s).\n2 to load previous Data\n3 to Exit.\n\nYour Answer: ";
    cin>>ans;

    if(ans == 1){
    
    char enterstudent = 'y';
    
    
    //***********************************************Student Sector*******************************************************

while (enterstudent == 'y' || enterstudent == 'Y') {

    stnode = studentdata(closingDate);

	//********************Send Student Data in binary tree arranged merit-wise********************************************
	student* ptr = studenttree->insert(stnode, stnode.getMerit());
//Remove Extra Data
    cout<<"\n\n********************Student Data in binary tree arranged Merit-Wise********************************************\n\n";

	//******************Create Open, reserved, sports, out of province trees for IT, BBA, LAW, Commerce, English***************
		//each dept category ITOpen will sort address(ptr) of the student from binary tree with respect to merit**********************************
    deptslt(ptr, stnode);
    ptr->setAppliedFields(savemainfiles);
    savemainfiles = "";
	//*******************Insert student CNIC and merit in Cnic_merit tree*************************************************
	cnic_merit->insert(stnode.getCnic(), stnode.getMerit(), ptr);
    
    cout << "Press 'y' to enter Student's Information or any other key to exit." << endl;
    cin >> enterstudent;
}
}
//********************Admin to update***************************************************************************************************
    else if(ans == 2){
        if (loaded == 1){
            cout<<"Data is already loaded.\n\n"<<endl;
            goto strt;}

        int loadfrom;
        cout<<"Press:\n1. To Load from Main File\n2 To load from sub-files\n\nYour Answer: ";
        cin>>loadfrom;

        if(loadfrom == 1){
            loadFromMainFile();
            cout<<"Loaded from main file"<<endl;
        }
        else if(loadfrom == 2){
            loadSubFiles();
            cout<<"Loaded from sub-files"<<endl;
        }
        loadeddata = 1;
        firsttime = false;
    }
    else if(ans == 3){
        exiting_save();
        return 0;
    }
    else{ cout<<"Wrong input\n\n\n"<<endl; goto addData; }

    }
    else if(l == 2) { goto postadmin; }
    else if(l == 3) { exiting_save(); return 0; }
    else{ cout<<"Wrong input\n\n\n"<<endl; goto strt; }

last_check:
    cout<<"\n\n\nPress:\n1 to Add More Students.\n2 to go to Post-Admission.\n3 to Exit.\n\nYour Answer: ";
    cin>>admin;
    if(admin == 1){
        goto preadmin;
    }
    else if(admin == 2){
postadmin:
    cout<<"\n\n\n************************Welcome to Post Admission Admin Console************************\n\nEnter The Admission Manager's data to login.\n"<<endl;

    cout<<"Enter username: ";
    cin>>username;
    cout<<"Enter password: ";
    cin>>password;

    if(Admin2.login(username, password)) { cout<<"\n\n************************Welcome Admin************************\n\n"<<endl; }
    else { cout<<"Wrong username or password"<<endl; goto last_check; }
    }

    else if(admin == 3) { exiting_save(); return 0; }
    else{ cout<<"Wrong input"<<endl; goto last_check; }

    admin = 0;

last_check1:
cout<<"Press:\n\n1 Find CNIC and merit.\n2 Load Previous Data.\n3 General Merit-Lists.\n4 Selected Merit-Lists.\n5 Save Applicant's Data\n\n\n6 Add more Students. \n7 Get Applicant Count.\n8 to Exit.\n\nYour Answer: ";
cin>>admin;
cout<<"\n\n\n";

if(admin == 1){
    string cnic;
    char update = 'n';
    cout<<"Enter CNIC: ";
    cin>>cnic;
    cnic_merit->search(cnic);
    cout<<"\n\n\n";
}

else if(admin == 2){
    if(loaded == 1) {
        cout<<"Data is already loaded.\n\n"<<endl;
        goto last_check1;
    }
        int loadfrom;
        cout<<"Press:\n1. To Load from Main File\n2 To load from sub-files\n\nYour Answer: ";
        cin>>loadfrom;

        if(loadfrom == 1){
            loadFromMainFile();

            cout<<"*******************************Successfully Loaded from Main File*******************************"<<endl;
        }
        else if(loadfrom == 2){
            loadSubFiles();

            cout<<"*******************************Successfully Loaded from Sub Files*******************************"<<endl;
        }

        loadeddata = 1;
        firsttime = false;

}

else if(admin == 3){
    int dept, cat, print;
    cout<<"Press: \n1 for IT\n2 for Law\n3 for BBA\n4 for Commerce\n5 for English\n\nYour Answer: ";
    cin>>dept;
    cout<<"\n\n\n";
    cout<<"Press: \n1 for Open Merit\n2 for Reserved Quota\n3 for Sports Man\n4 for Out of Province\n\nYour Answer: ";
    cin>>cat;
    cout<<"\n\n\n";
    
    if(dept == 1){
        if(cat == 1){
            ito->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { ito->printgml("ito"); }
        }
        else if(cat == 2){
            itr->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { itr->printgml("itr"); }
        }
        else if(cat == 3){
            its->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { its->printgml("its"); }
        }
        else if(cat == 4){
            itp->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { itp->printgml("itp"); }
        }
    }

    else if(dept == 2){

        if(cat == 1){
            lawo->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { lawo->printgml("lawo"); }
        }
        else if(cat == 2){
            lawr->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { lawr->printgml("lawr"); }
        }
        else if(cat == 3){
            laws->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { laws->printgml("laws"); }
        }
        else if(cat == 4){
            lawp->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { lawp->printgml("lawp"); }
            }
    }

    else if(dept == 3){
        if(cat == 1){
            bbao->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { bbao->printgml("bbao"); }
        }
        else if(cat == 2){
            bbar->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { bbar->printgml("bbar"); }
        }
        else if(cat == 3){
            bbas->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { bbas->printgml("bbas"); }
        }
        else if(cat == 4){
            bbap->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { bbap->printgml("bbap"); }
            }
    }

    else if(dept == 4){
        if(cat == 1){
            commerceo->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { commerceo->printgml("commerceo"); }
        }
        else if(cat == 2){
            commercer->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { commercer->printgml("commercer"); }
        }
        else if(cat == 3){
            commerces->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { commerces->printgml("commerces"); }
        }
        else if(cat == 4){
            commercep->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { commercep->printgml("commercep"); }
            }
    }

    else if(dept == 5){
            if(cat == 1){
            englisho->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { englisho->printgml("englisho"); }
        }
        else if(cat == 2){
            englishr->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { englishr->printgml("englishr"); }
        }
        else if(cat == 3){
            englishs->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { englishs->printgml("englishs"); }
        }
        else if(cat == 4){
            englishp->print();
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            cout<<"\n\n\n";
            if(print == 1) { englishp->printgml("englishp"); }
            }
    }

cout<<"\n\n\n";

}

else if (admin == 4){
    int dept, cat, print, seats, startt = 0;
    cout<<"Press: \n1 for IT\n2 for Law\n3 for BBA\n4 for Commerce\n5 for English\n";
    cin>>dept;
    cout<<"Press: \n1 for Open Merit\n2 for Reserved Quota\n3 for Sports Man\n4 for Out of Province\n";
    cin>>cat;
    cout<<"Enter number of seats: ";
    cin>>seats;
    cout<<"Enter Starting Student number(i.e; 1 means from 1st student): ";
    cin>>startt;

    if(dept == 1){
        if(cat == 1){
            ito->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { ito->printout("ito",seats, startt); }
        }
        else if(cat == 2){
            itr->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { itr->printout("itr",seats, startt); }
        }
        else if(cat == 3){
            its->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { its->printout("its",seats, startt); }
        }
        else if(cat == 4){
            itp->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { itp->printout("itp",seats, startt); }
        }
    } 

    else if(dept == 2){

        if(cat == 1){
            lawo->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { lawo->printout("lawo",seats, startt); }
        }
        else if(cat == 2){
            lawr->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { lawr->printout("lawr",seats, startt); }
        }
        else if(cat == 3){
            laws->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { laws->printout("laws",seats, startt); }
        }
        else if(cat == 4){
            lawp->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { lawp->printout("lawp",seats, startt); }
            }
}

    else if(dept == 3){
        if(cat == 1){
            bbao->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { bbao->printout("bbao",seats, startt); }
        }
        else if(cat == 2){
            bbar->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { bbar->printout("bbar",seats, startt); }
        }
        else if(cat == 3){
            bbas->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { bbas->printout("bbas",seats, startt); }
        }
        else if(cat == 4){
            bbap->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { bbap->printout("bbap",seats, startt); }
            }
}

    else if(dept == 4){
        if(cat == 1){
            commerceo->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { commerceo->printout("commerceo",seats, startt); }
        }
        else if(cat == 2){
            commercer->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { commercer->printout("commercer",seats, startt); }
        }
        else if(cat == 3){
            commerces->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { commerces->printout("commerces",seats, startt); }
        }
        else if(cat == 4){
            commercep->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { commercep->printout("commercep",seats, startt); }
            }
}

    else if(dept == 5){
        if(cat == 1){
            englisho->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { englisho->printout("englisho",seats, startt); }
        }
        else if(cat == 2){
            englishr->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { englishr->printout("englishr",seats, startt); }
        }
        else if(cat == 3){
            englishs->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { englishs->printout("englishs",seats, startt); }
        }
        else if(cat == 4){
            englishp->print(seats, startt);
            cout<<"\n\nPress:\n1 to print merit list\nYour Answer: ";
            cin>>print;
            if(print == 1) { englishp->printout("englishp",seats, startt); }
            }
}

}

else if(admin == 5){
    int savetype = 0;
    cout<<"Press:\n1 to save in Main File\n2 to save in Sub-Files\n3 to save in Both Main and Sub Files.\n\nYour Answer: ";
    cin>>savetype;

    if(savetype == 1 || savetype == 3){ saveToMainFile(); }

//Remove Extra Data
    cout<<"************************Successfully Saved To Main File************************\n\n\n";

    if(savetype == 2 || savetype == 3){
    saveToSubFiles();

    }

//Remove Extra Data
    cout<<"************************Successfully Saved to Sub Files************************\n\n\n";
}

else if(admin == 6){ goto preadmin; }
else if(admin == 7){
    cout<<"-----------------------------------------\n"<<"Total Applicants: "<<studenttree->getcount()<<"\n-----------------------------------------"<<endl;
    cout<<"\n\n"<<"-----------------------------------------\n"<<"Category-wise:\n\n";           
    cout<<left<<setw(40)<<"-----------------------------------------\nIT Department:\n-----------------------------------------\n\nOpen Category Aplicants:               ";
    cout<<left<<setw(40)<<ito->getcount()<<setw(40)<<"\nReserved Category Aplicants:  "<<setw(40)<<itr->getcount()<<setw(40)<<"\nSports Category Aplicants:  "<<setw(40)<<its->getcount()<<setw(40)<<"\nProvince Category Aplicants:  "<<setw(40)<<itp->getcount()<<endl;
    cout<<left<<setw(40)<<"\n\n-----------------------------------------\nLaw Department:\n-----------------------------------------\n\nOpen Category Aplicants:               ";
    cout<<left<<setw(40)<<lawo->getcount()<<setw(40)<<"\nReserved Category Aplicants:  "<<setw(40)<<lawr->getcount()<<setw(40)<<"\nSports Category Aplicants:  "<<setw(40)<<laws->getcount()<<setw(40)<<"\nProvince Category Aplicants:  "<<setw(40)<<lawp->getcount()<<endl;
    cout<<left<<setw(40)<<"\n\n-----------------------------------------\nBBA Department:\n-----------------------------------------\n\nOpen Category Aplicants:               ";
    cout<<left<<setw(40)<<bbao->getcount()<<setw(40)<<"\nReserved Category Aplicants:  "<<setw(40)<<bbar->getcount()<<setw(40)<<"\nSports Category Aplicants:  "<<setw(40)<<bbas->getcount()<<setw(40)<<"\nProvince Category Aplicants:  "<<setw(40)<<bbap->getcount()<<endl;
    cout<<left<<setw(40)<<"\n\n-----------------------------------------\nCommerce Department:\n-----------------------------------------\n\nOpen Category Aplicants:               ";
    cout<<left<<setw(40)<<commerceo->getcount()<<setw(40)<<"\nReserved Category Aplicants:  "<<setw(40)<<commercer->getcount()<<setw(40)<<"\nSports Category Aplicants:  "<<setw(40)<<commerces->getcount()<<setw(40)<<"\nProvince Category Aplicants:  "<<setw(40)<<commercep->getcount()<<endl;
    cout<<left<<setw(40)<<"\n\n-----------------------------------------\nEnglish Department:\n-----------------------------------------\n\nOpen Category Aplicants:               ";
    cout<<left<<setw(40)<<englisho->getcount()<<setw(40)<<"\nReserved Category Aplicants:  "<<setw(40)<<englishr->getcount()<<setw(40)<<"\nSports Category Aplicants:  "<<setw(40)<<englishs->getcount()<<setw(40)<<"\nProvince Category Aplicants:  "<<setw(40)<<englishp->getcount()<<endl;
}
else if(admin == 8) { exiting_save(); return 0; }
else{ cout<<"Wrong input"<<endl; goto last_check1; }
cout<<"\n\nPress:\n1 to go back to Post-Admission Options\n2 to exit the Program. \n\nYour Answer: ";
cin>>admin;
cout<<"\n\n\n";

if(admin == 1) { goto last_check1; }
else if(admin == 2) { exiting_save(); return 0;}

exiting_save();

return 0;
}


