#include<bits/stdc++.h>
using namespace std;
int main(){
    string gram,part1,part2;
    string modifiedGram="",newGram="";
    int pos=0;
    cout<<"Enter production: A->";
    getline(cin,gram);
    int pipePos=gram.find('|');
    if(pipePos==string::npos){
        cout<<"Invalid Production!"<<endl;
        return 0;
    }
    part1=gram.substr(0,pipePos);
    part2=gram.substr(pipePos+1);
    //find common prefix
    while(pos<part1.length()&&pos<part2.length()&&part1[pos]==part2[pos]){
        modifiedGram+=part1[pos];
        pos++;
    }
    if(modifiedGram.empty()){
        cout<<"\nNO common prefix to left-factor."<<endl;
        return 0;
    }
    modifiedGram+="X";
    //remaining part of first production
    if(pos==part1.length())
        newGram+="$";
    else
        newGram+=part1.substr(pos);

    newGram+="|";
    //remaining part of second production
    if(pos==part2.length())
        newGram+="$";
    else
        newGram+=part2.substr(pos);
    //output
    cout<<"\nA->"<<modifiedGram<<endl;
    cout<<"X->"<<newGram<<endl;
    return 0;
}