#pragma once
#ifndef _STUDENT_H
#define _STUDENT_H
#include "adminchecks.h"


class student{
    private:
        int age,  test, matric, inter, x,  hafiz;
        float merit;
        string cnic, s_o_cnic,  inter_type,  name, s_o, email, province, city, gender, ph, bld_grp, applies;

    public:
	student(){};

    student(string cnic,string s_o_cnic,
        int age,
        int test,int matric,int inter,
        string inter_type,
        int hafiz,
        float merit,
        string name,string s_o,string email,string province,string city,string gender,string ph,string bld_grp){

    // Setters
    setCnic(cnic);
    setSOCnic(s_o_cnic);
    setAge(age);
    setTest(test);
    setMatric(matric);
    setInter(inter);
    setInterType(inter_type);
    setHafiz(hafiz);
    setMerit(merit);
    setName(name);
    setSO(s_o);
    setEmail(email);
    setProvince(province);
    setCity(city);
    setGender(gender);
    setPh(ph);
    setBldGrp(bld_grp);
        }

    // Setters
    void setCnic(string cnic) { this->cnic = cnic; }
    void setSOCnic(string s_o_cnic) { this->s_o_cnic = s_o_cnic; }
    void setAge(int age) { this->age = age; }
    void setTest(int test) { this->test = test; }
    void setMatric(int matric) { this->matric = matric; }
    void setInter(int inter) { this->inter = inter; }
    void setInterType(string inter_type) { this->inter_type = inter_type; }
    void setHafiz(int hafiz) { this->hafiz = hafiz; }
    void setMerit(float merit) { this->merit = merit; }
    void setName(string name) { this->name = name; }
    void setSO(string s_o) { this->s_o = s_o; }
    void setEmail(string email) { this->email = email; }
    void setProvince(string province) { this->province = province; }
    void setCity(string city) { this->city = city; }
    void setGender(string gender) {if(gender == "m"){ gender = "M";}else if(gender == "f"){gender = "F";}this->gender = gender; }
    void setPh(string ph) { this->ph = ph; }
    void setBldGrp(string bld_grp) { this->bld_grp = bld_grp; }
    void setAppliedFields(string appliedd) { this->applies = appliedd; }
    void setAppliedFieldsextend(string appliedd) { this->applies += appliedd; }

    // Getters
    string getCnic() { return cnic; }
    string isHafiz() { if(hafiz == 1){return "Yes";}else{return "No";} }
    string getSOCnic() { return s_o_cnic; }
    int getAge() { return age; }
    int getTest() { return test; }
    int getMatric() { return matric; }
    int getInter() { return inter; }
    string getInterType() { return inter_type; }
    int getHafiz() { return hafiz; }
    float getMerit() { return merit; }
    string getName() { return name; }
    string getSO() { return s_o; }
    string getEmail() { return email; }
    string getProvince() { return province; }
    string getCity() { return city; }
    string getGender() { return gender; }
    string getPh() { return ph; }
    string getBldGrp() { return bld_grp; }
    string getAppliedFields() { return applies; }
};

class node{
    private:
        float merit;
        student studentnode;
        node* left;
        node* right;
    public:
        node(){
            left = NULL;
			right = NULL;
        }
        node(student st, float merit){
            this->studentnode = st;
            this->merit = merit;
            this->left = NULL;
            this->right = NULL;
        }
        void setstudentnode(student st) { studentnode = st; }
        void setLeft(node* left) { this->left = left; }
        void setRight(node* right) { this->right = right; }
        float getmerit() { return this->merit; }
        node* getLeft() { return this->left; }
        node* getRight() { return this->right; }
        student getstudentnode() { return this->studentnode; }
		student& getstudentnodeaddress() { return studentnode; }
};

class stdtree{
    private:
        node* root;
        int count;
    public:
        stdtree() { this->root = NULL; count = 0;}

        student* insert(student studentnode, float merit){
            node* newNode = new node(studentnode, merit);
            if(this->root == NULL) { this->root = newNode; }
            else{
                node* temp = this->root;
                recursivefn(temp, merit, newNode);
            }
            count++;
            return &(newNode->getstudentnodeaddress());
        }

        int getcount() { return count; }

        student* getnodeaddress(string cnic, float merit){
            node* temp = this->root;
            while(temp != NULL){
                if(temp->getmerit() == merit){
                    if(temp->getstudentnodeaddress().getCnic() == cnic) { return &(temp->getstudentnodeaddress()); }
                }
                else if(merit < temp->getmerit()) { temp = temp->getLeft(); }
                else { temp = temp->getRight(); }

            }

            return NULL;
        }

        void recursivefn(node* currentnode, float merit, node* newNode){
            if(merit < currentnode->getmerit()){
                    if(currentnode->getLeft() != NULL ) { recursivefn(currentnode->getLeft(), merit, newNode); }
                    else { currentnode->setLeft(newNode); }
                    
                }
            else if(merit > currentnode->getmerit()){
                    if(currentnode->getRight() != NULL ) { recursivefn(currentnode->getRight(), merit, newNode); }
                    else { currentnode->setRight(newNode); }
                }
        }

        void print(){
            sr = 0;
            genheader();
            print(this->root);
        }

        void print(node* root){
            
            if(root != NULL){
                print(root->getRight());
                cout<<left<<setw(5)<<++sr<<setw(nw)<<root->getstudentnodeaddress().getName()<<setw(snw)<<root->getstudentnodeaddress().getSO()<<setw(matricw)<<root->getstudentnodeaddress().getMatric()<<setw(interw)<<root->getstudentnodeaddress().getInter()<<setw(pw)<<root->getstudentnodeaddress().getProvince()<<setw(aw)<<root->getstudentnodeaddress().getMerit()<<endl;
                print(root->getLeft());
            }
        }

        void save(){
            int sr = 0;
            save(this->root);
            ofstream catfile;

            if (loaded == 1) { catfile.open("Saved_data/AllApplicantData.txt", std::ios::trunc); }
            else if (loaded == 0) { catfile.open("Saved_data/AllApplicantData.txt", std::ios::app); }

            saveddata = sss.str();
            catfile<<saveddata;
            catfile.close();
            saveddata = "";
            sss.str("");

        }

        void save(node* root){
            if(root != NULL){
                save(root->getRight());

                sr++;
                sss
                <<root->getstudentnodeaddress().getCnic()<<","
                <<root->getstudentnodeaddress().getSOCnic()<<","
                <<to_string(root->getstudentnodeaddress().getAge())<<","
                <<to_string(root->getstudentnodeaddress().getTest())<<","
                <<to_string(root->getstudentnodeaddress().getMatric())<<","
                <<to_string(root->getstudentnodeaddress().getInter())<<","
                <<root->getstudentnodeaddress().getInterType()<<","
                <<to_string(root->getstudentnodeaddress().getHafiz())<<","
                <<to_string(root->getstudentnodeaddress().getMerit())<<","
                <<root->getstudentnodeaddress().getName()<<","
                <<root->getstudentnodeaddress().getSO()<<","
                <<root->getstudentnodeaddress().getEmail()<<","
                <<root->getstudentnodeaddress().getProvince()<<","
                <<root->getstudentnodeaddress().getCity()<<","
                <<root->getstudentnodeaddress().getGender()<<","
                <<root->getstudentnodeaddress().getPh()<<","
                <<root->getstudentnodeaddress().getBldGrp()<<","
                <<root->getstudentnodeaddress().getAppliedFields()
                <<"\n";
                save(root->getLeft());
            }

        }

};

#endif // !_STUDENT_H