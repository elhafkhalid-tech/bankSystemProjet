#pragma once
#include <iostream>
#include <string>
#include "clsDate.h"
using namespace std;
class clsInputValidate
{
public:
	static bool IsNumberBetween(short Number, short from, short to)
	{
		return Number <= to && Number >= from;
	}
	static bool IsNumberBetween(int Number, int from, int to)
	{
		return Number <= to && Number >= from;
	}
	static bool IsNumberBetween(float Number, float from, float to)
	{
		return Number <= to && Number >= from;
	}
	static bool IsNumberBetween(double Number, double from, double to)
	{
		return Number <= to && Number >= from;
	}
	static bool IsDateBetween(clsDate Date, clsDate StarDate, clsDate DateTo)
	{
		return !((clsDate::CompareDate(Date, StarDate) == clsDate::EnCompare::before ||
			clsDate::CompareDate(Date, DateTo) == clsDate::EnCompare::After)
			&&
			(clsDate::CompareDate(Date, StarDate) == clsDate::EnCompare::After ||
				clsDate::CompareDate(Date, DateTo) == clsDate::EnCompare::before));
	}
	static int ReadIntNumber(string Message = "Invalid Number, Enter again? : ")
	{
		int Number = 0;

		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << Message;
		}
		return Number;
	}
	static float ReadFloatNumber(string Message = "Invalid Number, Enter again? : ")
	{
		float Number = 0;

		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << Message;
		}
		return Number;
	}
	static double ReadDblNumber(string Message = "Invalid Number! Enter again? : ")
	{
		double Number;
		cin >> Number;
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << Message;
			cin >> Number;
		}
		return Number;
	}
	static int ReadIntNumberBetween(int from, int to, string Message = "Number is not within range! Enter again ? : ")
	{
		int Number = ReadIntNumber();
		while (!IsNumberBetween(Number, from, to))
		{
			cout << Message;
			Number = ReadIntNumber();
		}
		return Number;
	}
	static short ReadShortNumberBetween(short from, short to, string Message = "Number is not within range! Enter again ? : ")
	{
		short Number = ReadIntNumber();
		while (!IsNumberBetween(Number, from, to))
		{
			cout << Message;
			Number = ReadIntNumber();
		}
		return Number;
	}
	static double ReadDblNumberBetween(double from, double to, string Message = "Number is not within range! Enter again ? : ")
	{
		double Number = ReadDblNumber();
		while (!IsNumberBetween(Number, from, to))
		{
			cout << Message;
			Number = ReadDblNumber();
		}
		return Number;
	}
	static bool IsValidateDate(clsDate Date)
	{
		return clsDate::IsValidDate(Date);
	}
	static string ReadString()
	{
		string S = "";
		getline(cin >> ws, S);
		return S;
	}
};

