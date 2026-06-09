#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// converting all uppercase letter or string into lowercase
string toLowerCase(string str){
    for(int i=0; i<str.length(); i++){
        if(str[i]>='A' && str[i]<='Z'){
            str[i] = str[i]+32;    // we use ASCII ( 97-65=32)
           }
    }
    return str;
}

int main(){
    string filename = "logs.txt";
    ifstream checkFile(filename);
    if(!checkFile){
        cout<<"creating sample 'logs.txt' file ...." <<endl;
        ofstream createSample(filename);
        createSample<<"Error: Your Disk Full. Please Clean up\n";
        createSample<<"Info: Started\n";
        createSample<<"Warning: Low Memory\n";
        createSample<<"Error: File Missing\n";
        createSample.close();
    }else{
        checkFile.close();
    }

    ifstream file(filename);
    if(!file){
        cout<<"Error: Could not open"<<filename<<endl;
        return 1;
    }

    string line;
    int errorCount = 0;
    int warningCount = 0;
    int infoCount = 0;
    int currentLineNumber = 0;

    vector<int>errorLines;

    cout<<"Reading and analyzing the logs file...\n"<<endl;

    // Read the file line by line
    while(getline(file,line)){
        currentLineNumber++;

        //convert the entire line into lowercase

        string lowerLine = toLowerCase(line); // recall the upperlowecase function for converting the entire line into lowercase

        if(lowerLine.length()>=4 && lowerLine.substr(0,4)=="Error"){
            errorCount++;
            errorLines.push_back(currentLineNumber); // store the line number

        }
        else if(lowerLine.length()>=7 && lowerLine.substr(0,7)=="Warning"){
            warningCount++;
        }
        else if(lowerLine.length()>=3 && lowerLine.substr(0,3)== "info"){
            infoCount++;
        }
    }

    file.close(); // always close the file stream when done

    cout<<"Analysis Report"<<endl;
    cout<<"Warning Count : " <<warningCount<<endl;
    cout<< "Info Count : " <<infoCount<<endl;
    cout<< "----------"<<endl;

    if(errorCount>0){
        cout<<"Lines with errors:";
        for(int i=0; i<errorLines.size(); i++){
            cout<<errorLines[i]<<" ";
        }
        cout<<endl;
    }else{
        cout<<"No errors found"<<endl;
    }

    cout<<"Most Frequent Type: ";
    if(errorCount>=warningCount && errorCount>=infoCount){
        cout<< "Error (" <<errorCount<< " occurrences)" <<endl;
    }
    else if(warningCount>=errorCount && warningCount>= infoCount){
        cout<<"Warning (" <<warningCount <<" occurrences)"<<endl;
    }
    else{
        cout<< "Info(" <<infoCount << " occurrences)"<<endl;
    }
    return 0;
}



