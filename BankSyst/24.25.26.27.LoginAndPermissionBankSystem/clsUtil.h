#pragma once
#include <iostream>
#include "clsDate.h";
using namespace std;
class clsUtil
{
public:
    enum enRandom { SmaalLetters = 1, CapitalLetters = 2, Digit = 3, SpetialCharacter = 4, MixChars = 5 };
	static void Srand()
	{
		srand((unsigned)time(NULL));
	}
	static int RandomNumber(int from, int to)
	{
		int Random = rand() % (to - from + 1) + from;
		return Random;
	}
	static char GetRandomcharacter(enRandom chartype)
    {
        switch (chartype)
        {
            if (chartype == MixChars)
            {
                chartype = enRandom(RandomNumber(1, 3));
            }

        case enRandom::SmaalLetters:
        {
            return char(RandomNumber(97, 122));
            break;
        }
        case enRandom::CapitalLetters:
        {
            return char(RandomNumber(65, 90));
            break;
        }
        case enRandom::Digit:
        {
            return char(RandomNumber(48, 57));
            break;
        }
        case enRandom::SpetialCharacter:
        {
            return char(RandomNumber(33, 47));
            break;
        }
        
        }
    }
    static string GenerateWord(enRandom type, int lenght)
    {
        string word = "";

        for (int i = 1; i <= lenght; i++)
        {
            word = word + GetRandomcharacter(type);
        }
        return word;
    }
    static string GenerateKey(enRandom type)
    {
        string OneLigne = "";
            OneLigne = GenerateWord(type, 4) + "-";
            OneLigne = OneLigne + GenerateWord(type, 4) + "-";
            OneLigne = OneLigne + GenerateWord(type, 4) + "-";
            OneLigne = OneLigne + GenerateWord(type, 4);
        
        return OneLigne;
    }
    static void GenerateKeys(enRandom type ,int Numberofkey)
    {

        for (int i = 1; i <= Numberofkey; i++)
        {
            cout << "Key [ " << i << " ]  :  " << GenerateKey(type) << endl;
        }
    }
    static void Swap(int &x,int &y)
    {
        int Template = 0;
        Template = x;
        x = y;
        y = Template;
    }
    static void Swap(double& x,double&y)
    {
        int Template = 0;
        Template = x;
        x = y;
        y = Template;
    }
    static void Swap(string &S1, string &S2)
    {
       string Template = "";
       Template = S1;
       S1 = S2;
       S2 = Template;
    }
    static void Swap(clsDate &date1, clsDate &date2)
    {
        clsDate::SwapDates(date1, date2);
    }
    static void ArrayAfterShuffle(int Arr[100], int arrlenght)
    {
        for (int i = 0; i < arrlenght; i++)
        {
            Swap(Arr[RandomNumber(1, arrlenght) - 1], Arr[RandomNumber(1, arrlenght) - 1]);
        }
    }
    static void ArrayAfterShuffle(string Arr[100], int arrlenght)
    {
        for (int i = 0; i < arrlenght; i++)
        {
            Swap(Arr[RandomNumber(1, arrlenght) - 1], Arr[RandomNumber(1, arrlenght) - 1]);
        }
    }
    static void FillArrayFrom1ToN(int Arr[100], int arrlenght,int from,int to)
    {
        for (int i = 0; i < arrlenght; i++)
            Arr[i] = RandomNumber(from, to);
    }
    static void FillArrayWithRandomWords(string Arr[100], int arrlenght, enRandom type, int length)
    {
        for (int i = 0; i < arrlenght; i++)
            Arr[i] = GenerateWord(type, length);
    }
    static void FillArrayWithRandomKeys(string Arr[100], int arrlenght, enRandom type)
    {
        for (int i = 0; i < arrlenght; i++)
            Arr[i] = GenerateKey(type);
    }
    static string Tab(int Number)
    {
        string t = "";
        for (int i = 0;i < Number;i++)
        {
            t = t + "\t";
        }
        return t;
    }
    static string EncryptText(string Text, short Encryptionkey)
    {
        for (int i = 0; i <= Text.length(); i++)
        {
            Text[i] = char((int)Text[i] + Encryptionkey);
        }
        return Text;
    }
    static string DecryptText(string Text, short Encryptionkey)
    {
        for (int i = 0; i <= Text.length(); i++)
        {
            Text[i] = Text[i] = char((int)Text[i] - Encryptionkey);
        }
        return Text;
    }
    static string NumberToText(int Number)
    {
        if (Number == 0)
        {
            return "";
        }
        if (Number >= 1 && Number <= 19)
        {
            string arr[20] =
            { "","One","Two","Three","Four","Five","Six","Seven","Eight","Nine","Ten",
                "Eleven","Twelve","Thirteen","Fourteen","Fifteen","Sixteen","Seventeen","Eighteen","Nineteen"
            };
            return arr[Number] + " ";
        }
        if (Number >= 20 && Number <= 99)
        {
            string arr[] =
            {
                "","","Twenty","Thirty","Fourty","Fifty","Sixty","Seventy","Eighty","Ninety"
            };
            return arr[Number / 10] + " " + NumberToText(Number % 10);
        }
        if (Number >= 100 && Number <= 199)
        {
            return  "One Hundred " + NumberToText(Number % 100);
        }
        if (Number >= 200 && Number <= 999)
        {
            return NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
        }
        if (Number >= 1000 && Number <= 1999)
        {
            return "One Thousand " + NumberToText(Number % 1000);
        }
        if (Number >= 2000 && Number <= 999999)
        {
            return NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
        }
        if (Number >= 1000000 && Number <= 1999999)
        {
            return "One Milion " + NumberToText(Number % 1000000);
        }
        if (Number >= 2000000 && Number <= 999999999)
        {
            return NumberToText(Number / 1000000) + "Milions " + NumberToText(Number % 1000000);
        }
        if (Number >= 1000000000 && Number <= 1999999999)
        {
            return "One Bilion " + NumberToText(Number % 1000000000);
        }
        else
        {
            return NumberToText(Number / 1000000000) + "Bilions " + NumberToText(Number % 1000000000);
        }
    }
};

