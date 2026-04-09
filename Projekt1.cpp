#include <iostream>
//#include <math.h>
#include <fstream>
#include <string.h>
#include <vector>
#include <random>
#include <algorithm> // für die Remove-Funktionen
using namespace std;



// kleine Hilffunktion definieren
void Strich(){

    cout << "________________________________________________________________________________________________"<<endl<<endl;
}

// Statistikfunktion definieren
void Ausgabe(int richtigeAntwort,int falscheAntwort){
    cout<<"\t\t\t\t########### STATISTIK ###########"<<endl;
    Strich();
    cout<<"Richtig beantwortete Fragen:"<<"\t"<<richtigeAntwort<<endl;
    cout<<"Falsch beantwortete Fragen:"<<"\t"<<falscheAntwort<<endl;


}
// Fragestellungfunktion definineren
int schiesslos(vector<string> &fragenliste,
    vector<string> &möglichkeitenliste,            // Vektoren definieren, um Fragen, Optionen und Antworten zu speichern.
    vector<string> &antowrtenliste,                 // Referenzen
    int &FragenAnzahl, int &x){                    // integer für Fragenanzahl und zufällige Zahl definieren.

        int nächsteFrage;
        random_device rd;
        mt19937 gen(rd()); 
        uniform_int_distribution <> distrib(1, 1549);   // Zufällige Zahl generieren
        x = distrib(gen);

        
        
        nächsteFrage = x % FragenAnzahl;               // der Bereich korrigieren
        

        string Fragetext = fragenliste[nächsteFrage];     // aufgerufte Frage speichern

        cout <<"Die Frage lautet: "<<Fragetext.erase(0,3)<<endl;  // Die Frage ausgeben und entfernen der Zeichen ">>>" am Anfanf
        Strich();
        string möglichkeitstext = möglichkeitenliste[nächsteFrage];  // Die dazugehörige Optioenen speichern
        cout << möglichkeitstext.erase(0,3) <<endl<<endl;            // Die Optionen ausgeben und ">>> am Anfang entfernen"
        cout <<antowrtenliste[nächsteFrage]<<endl;
        cout<<"Geben Sie bitte die Antwort als Zahl ein (1 bis 4):";
        string Antwort;                                                // Die Eingabe definieren
        cin>>Antwort;
        string Antworttext = antowrtenliste[nächsteFrage];             // Richtige Antwort speichern
        Antworttext.erase(0,1);
        Antworttext.erase(remove(Antworttext.begin(), Antworttext.end(), ' '), Antworttext.end()); // Erase-Remove-Idiom: Entfernt alle Leerzeichen (' ') aus der Zeichenkette.
        //                                                                                          (Alle Nicht-Leerzeichen werden nach vorne verschoben, der Rest wird abgeschnitten.)
        
        // Antwort.erase(remove(Antwort.begin(), Antwort.end(), ' '), Antwort.end());
        string korrekteAntwortZahl = Antworttext.substr(0, 1);
        
        if (Antwort == korrekteAntwortZahl) 
        {
            cout<<"Sie haben die richtige Antwort gefunden!"<<endl; // Prüfen ob die eingegebene Antwort richtig ist
            return 0;
            
        }
         else if (Antwort =="1"|| Antwort =="2" || Antwort =="3" || Antwort =="4") 
         {                                                                              // Prüfen ob die eingegebene Antwort eine von der 4 Optionen ist
            cout<<"Leider haben Sie die richtige Antwort nicht gefunden."<<endl;
            return 1;
         }
         
        
        else 
        {
            cout<<"Bitte geben Sie eine Zahl zwischen 1 und 4 ein. Ihre Antwort wurde als falsch anerkannt!"<<endl;  // Falls was anders eingegeben wird.
            return 1;
        }
        
        
        
        
        

}



        

    

int main(){
    const string CLEAR_SCREEN = "\033[2J\033[1;1H";  // eine initalisierung um alles auf dem Bildschirm zu löschen(Nur für MAC)
      

    vector <string> antowrtenliste;
    //                                          Antwortenliste definieren
    int Antowrtenanzahl = 0;

    //////////////
    string Fragen;
    //                                         Fragenliste definieren
    vector <string> fragenliste;
        
    int FragenAnzahl = 0;                   // Fragenzähler
   /////////////
    string Möglichkeiten;
//                                          //Antwortmöglichkeitenliste definieren
    vector <string> möglichkeitenliste;

    int möglichkeitenanzahl = 0;
    
    
    ifstream quiz;
    quiz.open("Fragen_INFO1.txt");      // Die Datei lesen
    if (quiz.good())
    {
        
        while (getline(quiz, Fragen))
        {
            if (Fragen.find(">>>") == 0)
            {
                
                //cout<<Fragen<<endl;
                fragenliste.push_back(Fragen); // Die Fragen speichern. Die nachkommende Fragen werden immer am ende des Vekotrs gespeichert.
            
                FragenAnzahl++;
            
            }
            else if (Fragen.find(">>") == 0)
            {
                //cout<<Fragen<<endl;
                möglichkeitenliste.push_back(Fragen);  // Die Antwortoptionen speichern
                möglichkeitenanzahl++;
            }
            else if (Fragen.find(">") == 0)
            {
                //cout<<Fragen<<endl;
                antowrtenliste.push_back(Fragen); // Richtige Lösungen speichern
                Antowrtenanzahl++;

            }
            
            
            
        }
        
        //cout<<FragenAnzahl<<endl;
        //cout<<fragenliste.size()<<endl;
        //cout<<antowrtenliste.size()<<endl;
    
    }
    quiz.close();
    
    int x;


    cout<<"\t###########  Wilkommen zu meinem Quiz!  ##########"<<endl;
    Strich();
    cout<<"\t-Wenn sie weiter mit dem Quiz machen wollen, geben Sie bitte ´ja´ ein."<<endl;  // Anfang
    cout<<"\t-Wenn sie das Programm beenden wollen geben Sie bitte ´nein´ ein!"<<endl;
    Strich();


    string eingabe;
    cout<<"Wollen Sie weiter?"<<endl<<"Antwort:";
    cin>>eingabe;
    cout<<CLEAR_SCREEN;
    string eingabe1;
    int richtigeAntwort = 0;
    int falscheAntwort = 0;



    int ergebnis;
     if (eingabe == "nein")
     {
        cout<<"\t\t\t\tProgramm erfolgreich beendet!"<<endl;  // Fragen ob der Benutzer den Test fortsetzen möchte.
        return 0;
     }else if (eingabe == "ja")
     {
        do
        {
            ergebnis = schiesslos(fragenliste, möglichkeitenliste, antowrtenliste, FragenAnzahl, x);  // Ausgabe der Funktion speichern
            if (ergebnis==1)
            {
                falscheAntwort++;
            }else if (ergebnis==0)              //                      Fälle unterscheiden
            {
                richtigeAntwort++;
            }
            
            while (true)
            {
                cout<<"Wollen Sie weitermachen?('ja' oder 'nein')"<<endl<<"Antwort: ";

                cin>>eingabe1;
                cout<<CLEAR_SCREEN;
                if (eingabe1 == "nein")//                   Fragen ob der Nutzer den Test forstsetzen möchte
                {
                    Ausgabe(richtigeAntwort, falscheAntwort);
                    cout<<"\t\t\t\tProgramm erfolgreich beendet!"<<endl;  // Statistik ausgeben

                    return 0;
                }
                else if (eingabe1 == "ja")
                {
                    break;
                }
                
                else{

                    cout<<"Ungültige Eingabe!"; //                      Fals was anders eingegeben wird, wird nochmal gefragt.
                }
            
            }
            
           
            


        } while (eingabe1 == "ja");
        

        
        }
        else
        cout<<"Ungültige Eingabe. Programm beendet!"<<endl;
        return 0;
        
    return 0;
}



/*
Projektarbeit 1 – Quizz

    Ihsan Egeli


Ich stimme der Veröffentlichung meines Source Code mit Namensnennung zu.

Copyright (C) 2025 Ihsan Egeli
SPDX-License-Identifier: MIT
*/




