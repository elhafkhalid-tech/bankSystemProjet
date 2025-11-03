#pragma once
#include<iostream>
#include<vector>
using namespace std;
class clsString
{
private:
    string _value;
public:
    clsString()
    {
        _value = "";
    }
    clsString(string value)
    {
        _value = value;
    }
    void SetValue(string value)
    {
        _value = value;
    }
    string GetValue()
    {
        return _value;
    }
    __declspec(property(get = GetValue, put = SetValue)) string value;
    static short Length(string S1)
    {
        return S1.length();
    }
    short Length()
    {
        return _value.length();
    }
    static short CountWords(string S1)
    {
        string delim = " "; // delimiter
        short Counter = 0;
        short pos = 0;
        string sWord; // define a string variable
        // use find() function to get the position of the  delimiters
        while ((pos = S1.find(delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos); // store the word
            if (sWord != "")
            {
                Counter++;
            }
            //erase() until positon and move to next word.
            S1.erase(0, pos + delim.length());
        }
        if (S1 != "")
        {
            Counter++; // it counts the last word of the string.
        }
        return Counter;
    }
    void CountWords()
    {
        cout << "\nNumber of words : " << CountWords(_value);
    };
    static void PrintFirstLetterOfEachWord(string S1)
    {
        bool IsFirstLeter = true;

        for (int i = 0;i < S1.length();i++)
        {
            if (S1[i] != ' ' && IsFirstLeter)
            {
                cout << S1[i] << "     ";
            }
            IsFirstLeter = (S1[i] == ' ' ? true : false);
        }

    }
    void PrintFirstLetterOfEachWord()
    {
        cout << "\nfirst letter of each word in string : ";
        PrintFirstLetterOfEachWord(_value);
    }
    static string UpperFirstLetterOfEachWOrd(string S1)
    {
        bool IsfirstLetter = true;
        for (int i = 0;i < S1.length();i++)
        {
            if (S1[i] != ' ' && IsfirstLetter)
            {
                S1[i] = toupper(S1[i]);
            }
            IsfirstLetter = S1[i] == ' ' ? true : false;
        }
        return S1;
    }
    void UpperFirstLetterOfEachWOrd()
    {
        cout << "\nUpper first letter of each word in string : " << UpperFirstLetterOfEachWOrd(_value) << endl;
    }
    static string LowerFirstLetterOfEachWord(string S1)
    {
        bool IsFirstLetter = true;
        for (int i = 0;i < S1.length();i++)
        {
            if (S1[i] != ' ' && IsFirstLetter)
            {
                S1[i] = tolower(S1[i]);
            }
            IsFirstLetter = S1[i] == ' ' ? true : false;
        }
        return S1;
    }
    void LowerFirstLetterOfEachWord()
    {
        cout << "Lower firs letter of each word in string : " << LowerFirstLetterOfEachWord(_value);
    }
    static string UpperAllString(string S1)
    {
        for (int i = 0;i < S1.length();i++)
        {
            S1[i] = toupper(S1[i]);
        }
        return S1;
    }
    void UpperAllString()
    {
        cout << "\nString after upper all letters : " << UpperAllString(_value);
    }
    static string LowerAllString(string S1)
    {
        for (int i = 0;i < S1.length();i++)
        {
            S1[i] = towlower(S1[i]);
        }
        return S1;
    }
    void LowerAllString()
    {
        cout << "\nString after lower all letters : " << LowerAllString(_value) << endl;
    }
    static char InvertCharacterCase(char char1)
    {
        return isupper(char1) ? towlower(char1) : toupper(char1);
    }
    static string InvertAllLettersCase(string S1)
    {
        for (int i = 0;i < S1.length();i++)
        {
            S1[i] = InvertCharacterCase(S1[i]);
        }
        return S1;
    }
    void InvertAllLettersCase()
    {
        cout << "\nString afte invert all letters : " << InvertAllLettersCase(_value);
    }
    static short CountSmallLetters(string S1)
    {
        short counter = 0;
        for (int i = 0;i < S1.length();i++)
        {
            if (islower(S1[i]))
            {
                counter++;
            }
        }
        return counter;
    }
    void CountSmallLetters()
    {
        cout << "\nSmall letters count : " << CountSmallLetters(_value);
    }
    static short CountCapitalLetters(string S1)
    {
        short counter = 0;
        for (int i = 0;i < S1.length();i++)
        {
            if (isupper(S1[i]))
            {
                counter++;
            }
        }
        return counter;
    }
    void CountCapitalLetters()
    {
        cout << "\nCapital letters count : " << CountCapitalLetters(_value);
    }
    static short CountSmallAndCapitalLetters(string S1, bool WhatToCount)
    {

        short Counter = 0;
        for (short i = 0; i < S1.length(); i++)
        {
            if (WhatToCount && isupper(S1[i]))
                Counter++;
            if (!WhatToCount && islower(S1[i]))
                Counter++;
        }
        return Counter;
    }
    void CountSmallAndCapitalLetters()
    {
        cout << "\nSmall Letters count : " << CountSmallAndCapitalLetters(_value, false);
        cout << "\nCapital Letters count : " << CountSmallAndCapitalLetters(_value, true);
    }
    static short CountSpecificLeters(string S1, char char1, bool matchcase = true)
    {
        short counter = 0;
        for (int i = 0;i < S1.length();i++)
        {
            if (matchcase)
            {
                if (tolower(S1[i]) == tolower(char1))
                    counter++;
            }
            else
            {
                if (S1[i] == char1)
                    counter++;
            }
        }
        return counter;
    }
    void CountSpecificLeters(char char1, bool matchcase = true)
    {
        cout << "\nLeter " << char1 << " count : " << CountSpecificLeters(_value, char1, matchcase);
    }
    static bool IsVowel(char char1)
    {
        char1 = tolower(char1);
        return (char1 == 'a') || (char1 == 'e') || (char1 == 'o') || (char1 == 'u') || (char1 == 'i');
    }
    static void PrintIsVowel(char char1)
    {
        if (IsVowel(char1))
            cout << "\nYes " << char1 << " is vowel";
        else
            cout << "\nNo " << char1 << " is not vowel";

    }
    static short CountVowels(string S1)
    {
        short counter = 0;
        for (int i = 0;i < S1.length();i++)
        {
            if (IsVowel(S1[i]))
                counter++;
        }
        return counter;
    }
    void CountVowels()
    {
        cout << "\nVowels Count in string : " << CountVowels(_value);
    }
    static void PrintAllVowelsInString(string S1)
    {
        for (int i = 0;i < S1.length();i++)
        {
            if (IsVowel(S1[i]))
                cout << S1[i] << "    ";
        }
    }
    void PrintAllVowelsInString()
    {
        cout << "\nAll vowels in string are : ";
        PrintAllVowelsInString(_value);
    }
    static void PrintEachWordInString(string S1, string delim)
    {
        short pos = 0;
        while ((pos = S1.find(delim)) != std::string::npos)
        {
            string sword = S1.substr(0, pos);
            if (sword != "")
            {
                cout << endl << sword;
            }
            S1.erase(0, pos + delim.length());
        }
        if (S1 != "")
        {
            cout << endl << S1;
        }
    }
    void PrintEachWordInString(string delim)
    {
        cout << "\nEach Word Of String are : ";
        PrintEachWordInString(_value, delim);
    }
    static short CountEachWordInString(string S1, string delim)
    {
        short counter = 0;
        short pos = 0;
        while ((pos = S1.find(delim)) != std::string::npos)
        {
            string sword = S1.substr(0, pos);
            if (sword != "")
            {
                counter++;
            }
            S1.erase(0, pos + delim.length());
        }
        if (S1 != "")
        {
            counter++;
        }
        return counter;
    }
    void CountEachWordInString(string delim)
    {
        cout << "\nNumber Of Word In String  : ";
        cout << CountEachWordInString(_value, delim);
    }
    static vector<string> Split(string S1, string Delim)
    {

        vector<string> vString;

        short pos = 0;
        string sWord; // define a string variable  

        // use find() function to get the position of the delimiters  
        while ((pos = S1.find(Delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos); // store the word   
           //if (sWord != "")
            // {
                vString.push_back(sWord);
           // }
            S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
        }

        if (S1 != "")
        {
            vString.push_back(S1); // it adds last word of the string.
        }

        return vString;

    }
    void Split(string delim)
    {
        vector <string> Vstring = Split(_value, delim);
        cout << "\nEach Word Of String using split string are : ";
        for (string& s : Vstring)
        {
            cout << endl << s;
        }
    }
    static string TrimRight(string S1)
    {
        for (int i = S1.length() - 1;i >= 0;i--)
        {
            if (S1[i] != ' ')
            {
                S1 = S1.substr(0, i + 1);
                return S1;
            }
        }
    }
    void TrimRight()
    {
        cout << "\nTrimString after TrimRight : " << TrimRight(_value);
        cout << "\nLength after trim right : " << TrimRight(_value).length();
    }
    static string TrimLeft(string S1)
    {
        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ')
            {
                S1 = S1.substr(i, S1.length() - i);
                return S1;
            }
        }
    }
    void TrimLeft()
    {
        cout << "\nTrimString after TrimLeft : " << TrimLeft(_value);
        cout << "\nLength after TrimLeft : " << TrimLeft(_value).length();
    }
    static string Trim(string S1)
    {
        return TrimRight(TrimLeft(S1));
    }
    void Trim()
    {
        cout << "\nTrimString after Trim : " << Trim(_value);
        cout << "\nLenght afetr Trim is : " << Trim(_value).length();
    }
    static string JoinString(vector <string> Vstring, string delim)
    {

        string S1 = "";
        for (string& s : Vstring)
        {
            S1 = S1 + s + delim;
        }
        S1 = S1.substr(0, S1.length() - delim.length());
        return S1;
    }
    static string JoinString(string arr[], short length, string delim)
    {

        string S1 = "";
        for (int i = 0;i < length;i++)
        {
            S1 = S1 + arr[i] + delim;
        }
        S1 = S1.substr(0, S1.length() - delim.length());
        return S1;
    }
    static string ReverseWordsInString(string S1)
    {
        vector<string> vString;
        string S2 = "";
        vString = Split(S1, " ");
        // declare iterator
        vector<string>::iterator iter = vString.end();
        while (iter != vString.begin())
        {
            --iter;
            S2 += *iter + " ";
        }
        S2 = S2.substr(0, S2.length() - 1); //remove last space.
        return S2;
    }
    void ReverseWordsInString()
    {
        cout << "\nString after Reverse word : ";
        cout << ReverseWordsInString(_value);
    }
    static string ReplaceWord(string S1, string StringToReplace, string sRepalceTo)
    {

        short pos = S1.find(StringToReplace);
        while (pos != std::string::npos)
        {
            S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);
            pos = S1.find(StringToReplace);
        }
        return S1;
    }
    void ReplaceWord(string StringToReplace, string sReplaceTo)
    {
        cout << "\nString after replace : " << StringToReplace << " To " << sReplaceTo << " :  ";
        cout << ReplaceWord(_value, StringToReplace, sReplaceTo);
    }
    static string ReplaceWordSplitString(string S1, string StringToReplace, string sRepalceTo, string delim)
    {

        vector <string> Vstring = Split(S1, delim);
        for (string& s : Vstring)
        {
            if (LowerAllString(s) == LowerAllString(StringToReplace))
            {
                s = sRepalceTo;
            }
        }
        return JoinString(Vstring, delim);
    }
    void ReplaceWordSplitString(string StringToReplace, string sRepalceTo, string delim)
    {
        cout << "\nString after replace : " << StringToReplace << " To " << sRepalceTo << " :  ";
        cout << ReplaceWordSplitString(_value, StringToReplace, sRepalceTo, delim);
    }
    static string RemovePunctuationFromString(string S1)
    {
        string S2 = "";
        for (int i = 0;i < S1.length();i++)
        {
            if (!ispunct(S1[i]))
            {
                S2 = S2 + S1[i];
            }
        }
        return S2;
    }
    void RemovePunctuationFromString()
    {
        cout << "\nString after remove puctuations : " << RemovePunctuationFromString(_value) << endl;
    }
};



