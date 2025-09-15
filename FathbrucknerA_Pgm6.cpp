//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
// Program: Opens 2 files to read hurricane data and state names to find the state with the most hits, most cat 5 hurricanes and organize all hurricanes data into a file and the terminal. 
// Process: Reads hurrican data from a file, then reads the full state name from another file, organizes data by catagorize into terminal, then finds the state with the most hits, finds the most cat5 and displays all states hit by cat5, and put the states data into a file by hurricanes cat 3 and above
// Results: Flordia was hit with the most hurricanes with 67, 3 states were hit with cat 5 hurricanes and they are Flordia, Louisiana, and Mississippi, Florida was hit with the most cat 5 hurricanes. 
//
// Class: CS2010
// Section: 1005
// Term: Fall 2024
// Author: Austin Fathbruckner Programming Fundamentals 10:30
// Program 6, FathbrucknerA_pgm6.cpp, November 18th 2024
// Reflection: I had a difficult time to make sure that the functions were called properly. Once that was fixed the program ran correctly. 
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

using namespace std;

const int MAX_STATE = 18;//*delcared constants and set up the file inputs and outputs.
const string DATA_FILE = "pgm6.txt";
const string STATE_LOOKUP_FILE = "statelookup.txt";
const string OUT_FILE = "out.txt";
ifstream pgm6; 
ofstream out;

int readHurricaneData(string stateAbbr[], int numHur[], int cat3Hur[], int cat4Hur[], int cat5Hur[], int num, string fName){//*reads hurricane data from file and puts it in an array after opening it and then closing it when done.
    pgm6.open(DATA_FILE);
    int numState;
    if(!pgm6.is_open()){
        cout << "error could not open file" << endl;
        return -1;
    }

    while(!pgm6.eof()){
        pgm6 >> stateAbbr[num];
        pgm6 >> numHur[num];
        pgm6 >> cat3Hur[num];
        pgm6 >> cat4Hur[num];
        pgm6 >> cat5Hur[num];
        numState = num;
        ++num;
    }
    pgm6.close();
    return numState;
    if(numState == -1){
        return 1;
    } 
}

int readStateLookUpTable(string stateAbbr[], string stateNames[], int num, string fName){//* gets the state name for the data from a file and makes sure it grabbs the whole word then closes the file.
    pgm6.open(STATE_LOOKUP_FILE);
    int numState;
    if(!pgm6.is_open()){
        cout << "error could not open file" << endl;
        return -1;
    }

    while(!pgm6.eof()){
        pgm6 >> stateAbbr[num];
        if(stateAbbr[num] == "NH" || stateAbbr[num] == "NJ" || stateAbbr[num] == "NY" || stateAbbr[num] == "NC" || stateAbbr[num] == "RI" || stateAbbr[num] == "SC"){
            pgm6.ignore();
            getline(pgm6, stateNames[num]);
        }
        else{
        pgm6 >> stateNames[num];
        }
        numState = num;   
        ++num;
    }
    pgm6.close();
    return num;
}

int mostHitState(int numHur[], int num){//*Finds the state with the most ammount of hits from hurricanes.
    int maxIndex = 0;
    for(int i = 0; i < num; ++i){
    if(numHur[i] > numHur[maxIndex]){
        maxIndex = i;
        }
    }
    return maxIndex;
}

void statesHitByCat5Hur(string stateNames[], int cat5Hur[], int num){//*finds states hit by cat 5 hurricans and displays it full name and the ammount, also finds the state hit with the most cat 5 hurricans.
    int indexOfStateHitByCat5Hur[MAX_STATE];
    int cntState = 0;
    int cat5Max = cat5Hur[0];
    string namCat5Max = stateNames[0];
    for(int i = 0; i < num; ++i){
        if(cat5Hur[i] > 0){
        indexOfStateHitByCat5Hur[i] = i;
        ++cntState;
        }
        if(cat5Hur[i] > cat5Max){
        cat5Max = i;
        namCat5Max = stateNames[i];
        }
    }  
    cout << "Among the 18 states, " << cntState << " states were hit by a Category 5 hurricanes between 1900 and 2000:" << endl;
    for(int i = 0; i < MAX_STATE; ++i){
        if(cat5Hur[i] > 0){
            cout << "- " << stateNames[i] << " with " << cat5Hur[i] << " Category 5 hurricane(s)" << endl;
        }
    }
    cout << namCat5Max << " was hit by the most Category 5 hurricanes during this period." << endl;
}

void printHurricaneData(string stateNames[], int numHur[], int cat3Hur[], int cat4Hur[], int cat5Hur[], int num){//*put in terminal the hurrican data by state, hits, and catagories of hurricans. 
    cout << setfill('=') << setw(70) << "" << endl;
    cout << setfill(' ') << left << setw(20) << "State Name" << setw(20) << "Hurricane Hits" << setw(10) << "CAT3" << setw(10) << "CAT4" << setw(10) << "CAT5" << endl;
    for(int i = 0; i < MAX_STATE; ++i){
        cout << left << setw(20) << stateNames[i] << setw(20) << numHur[i] << setw(10) << cat3Hur[i] << setw(10) << cat4Hur[i] << setw(10) << cat5Hur[i] << endl;
    }
    cout << setfill('=') << setw(70) << "" << endl;
    cout << setfill(' ');
}

void printHurricaneData(string stateNames[], int numHur[], int cat3Hur[], int cat4Hur[], int cat5Hur[], int num, string fName){//*put in out file the state name, and number of hurricans cat 3 and above.
    out.open(OUT_FILE);
    if(!out.is_open()){
        cout << "error could not open file" << endl;
        return;
    }

    out << left << setw(20) << "State Name" << setw(30) << "Total Hurricane Hits" << setw(10) << "Major Hurricane Hits (Category 3 and Above)" << endl;
    for(int i = 0; i < MAX_STATE; ++i){
        out << left << setw(20) << stateNames[i] << setw(30) << numHur[i] << setw(10) << (cat3Hur[i] + cat4Hur[i] + cat5Hur[i]) << endl;
    }
    out.close();
}

int main(){
    string stateAbbr[MAX_STATE];//*delcarations using ints for numbers and string for letters.
    string stateNames[MAX_STATE];
    int numHur[MAX_STATE];
    int cat3Hur[MAX_STATE];
    int cat4Hur[MAX_STATE];
    int cat5Hur[MAX_STATE];
    int cntCat3AndAbove[MAX_STATE];
    int numStates;
    int lookupSuccess;
    int mostHitIndex;

    readHurricaneData(stateAbbr, numHur, cat3Hur, cat4Hur, cat5Hur, 0, DATA_FILE);//* calls function and makes sure the file was sucsessly read.
    
    lookupSuccess = readStateLookUpTable(stateAbbr, stateNames, 0, STATE_LOOKUP_FILE);//* calls function and makes sure it was sucsessfly read. 
    
    printHurricaneData(stateNames, numHur, cat3Hur, cat4Hur, cat5Hur, numStates);//*calls function to print in terminal
    mostHitIndex = mostHitState(numHur, numStates);
    cout << "Between 1900 and 2000, " << stateNames[mostHitIndex] << " was hit by the most hurricanes, with a total of " << numHur[mostHitIndex] << "." << endl;//*displays state with most hurrican hits in terminal.
    statesHitByCat5Hur(stateNames, cat5Hur, numStates);//*function for cat 5 inforamtion
    printHurricaneData(stateNames, numHur, cat3Hur, cat4Hur, cat5Hur, numStates, OUT_FILE);//*calls function to print in out file. 

    return 0;
}