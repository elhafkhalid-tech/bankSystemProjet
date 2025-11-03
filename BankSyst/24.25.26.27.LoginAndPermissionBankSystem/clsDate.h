#pragma once
#include <iostream>
#include <vector>
#include <string>
#pragma warning(disable : 4996)
using namespace std;
class clsDate
{
private:
	short _day;
	short _month;
	short _year;
public:
	vector <string> Split(string S1, string delim)
	{
		vector <string> Vstring;
		short pos = 0;
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			string sword = S1.substr(0, pos);
			if (sword != "")
			{
				Vstring.push_back(sword);
			}
			S1.erase(0, pos + delim.length());
		}
		if (S1 != "")
		{
			Vstring.push_back(S1);
		}
		return Vstring;
	}
	clsDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		_year = now->tm_year + 1900;
		_month = now->tm_mon + 1;
		_day = now->tm_mday;
	}
	clsDate(short day, short month, short year)
	{
		_day = day;
		_month = month;
		_year = year;
	}
	clsDate(string date)
	{
		vector <string> VDate = Split(date, "/");
		_day = stod(VDate[0]);
		_month = stod(VDate[1]);
		_year = stod(VDate[2]);
	}
	clsDate(int Days, short year)
	{
		clsDate Date = ConvertTotalDaysToDate(Days, year);
		_day = Date.day;
		_month = Date.month;
		_year = Date.year;
	}
	void SetDay(short day)
	{
		_day = day;
	}
	short GetDay()
	{
		return _day;
	}
	__declspec(property(get = GetDay, put = SetDay)) short day;
	void SetMonth(short month)
	{
		_month = month;
	}
	short GetMonth()
	{
		return _month;
	}
	__declspec(property(get = GetMonth, put = SetMonth)) short month;
	void SetYear(short year)
	{
		_year = year;
	}
	short GetYear()
	{
		return _year;
	}
	__declspec(property(get = GetYear, put = SetYear)) short year;
	void Print()
	{
		cout << DateToString() << endl;
	}
	static string DateToString(clsDate Date)
	{
		return to_string(Date.day) + "/" + to_string(Date.month) + "/" + to_string(Date.year);
	}
	string DateToString()
	{
		return DateToString(*this);
	}
	static bool IsLeapYear(short year)
	{
		return (year % 400 == 0) || (year % 100 != 0 && year % 4 == 0);
	}
	void IsLeapYear()
	{
		IsLeapYear(_year);
	}
	static short NumberOfDaysInMonth(short month, short year)
	{
		short NumberOfdays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (month == 2) ? (IsLeapYear(year) ? 29 : 28) : NumberOfdays[month - 1];
	}
	void NumberOfDaysInMonth()
	{
		NumberOfDaysInMonth(_month, _year);
	}
	static short DayOfWeekOrder(short month, short year, short day)
	{
		short a = (14 - month) / 12;
		short y = year - a;
		short m = month + (12 * a) - 2;
		short x = y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12);
		short d = (day + x) % 7;
		return d;
	}
	static short DayOfWeekOrder(clsDate date)
	{
		return DayOfWeekOrder(date.day, date.month, date.year);
	}
	static string MonthName(short month)
	{
		string Name[] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
		return Name[month - 1];
	}
	string MonthName()
	{
		return MonthName(_month);
	}
	static string DayName(short DayOrder)
	{
		string Arr[7] = { "Sunday","Monday","Tuesday","wendsday","thursday","friday","saturday" };
		return Arr[DayOrder];
	}
	string DayName()
	{
		return DayName(DayOfWeekOrder(_month, _year, _day));
	}
	static bool IsWeekEnd(clsDate date)
	{
		short DayIndex = DayOfWeekOrder(date);
		return DayIndex == 6 || DayIndex == 0;
	}
	static bool IsBusinessDay(clsDate date)
	{
		return !IsWeekEnd(date);
	}
	static short GetVacationDays(clsDate date1, clsDate date2)
	{
		short VacationDays = 0;
		while (IsDate1BeforDate2(date1, date2))
		{
			if (IsBusinessDay(date1))
				VacationDays++;
			date1 = AddOneDay(date1);
		}
		return VacationDays;
	}
	short GetVacationDays(clsDate Date2)
	{
		return GetVacationDays(*this, Date2);
	}
	static int DaysFromBegining(short month, short year, short day)
	{
		short totaldays = 0;
		for (short i = 1; i < month; i++)
		{
			totaldays = totaldays + NumberOfDaysInMonth(i, year);
		}
		return totaldays + day;
	}
	int DaysFromBegining()
	{
		return DaysFromBegining(_month, _year, _day);
	}
	static clsDate ConvertTotalDaysToDate(short totaldays, short year)
	{
		clsDate date;

		short RemainingDays = totaldays;
		short MonthDays = 0;
		date.year = year;
		date.month = 1;
		while (true)
		{
			MonthDays = NumberOfDaysInMonth(date.month, year);
			if (RemainingDays > MonthDays)
			{
				RemainingDays = RemainingDays - MonthDays;
				date.month++;
			}
			else
			{
				date.day = RemainingDays;
				break;
			}
		}
		return date;
	}
	clsDate ConvertTotalDaysToDate(short totaldays)
	{
		return ConvertTotalDaysToDate(totaldays, _year);
	}
	static int NumberOfDayFromBginingOfYear(short day, short month, short year)
	{
		short TotalDays = 0;
		for (short i = 1; i < month; i++)
		{
			TotalDays += NumberOfDaysInMonth(i, year);
		}
		return TotalDays + day;
	}
	int NumberOfDayFromBginingOfYear()
	{
		return NumberOfDayFromBginingOfYear(_day, _month, _year);
	}
	static bool IsLastDayInMonth(clsDate Date)
	{
		return (Date.day == NumberOfDaysInMonth(Date.month, Date.year));
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}
	static bool IsLastMonthInYear(short month)
	{
		return month == 12;
	}
	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(_month);
	}
	static bool IsDate1LessToDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1.year < Date2.year) ? true : ((Date1.year == Date2.year) ? (Date1.month < Date2.month ? true : (Date1.month == Date2.month ? Date1.day < Date2.day : false)) : false);
	}
	bool IsDate1LessToDate2(clsDate Date2)
	{
		return IsDate1LessToDate2(*this, Date2);
	}
	static clsDate AddOneDay(clsDate Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date.month))
			{
				Date.day = 1;
				Date.month = 1;
				Date.year++;
			}
			else
			{
				Date.day = 1;
				Date.month++;
			}
		}
		else
		{
			Date.day++;
		}
		return Date;
	}
	void AddOneDay()
	{
		*this = AddOneDay(*this);
	}
	static void  SwapDates(clsDate& Date1, clsDate& Date2)
	{

		clsDate TempDate;
		TempDate = Date1;
		Date1 = Date2;
		Date2 = TempDate;

	}
	static clsDate IncreaseDateByOneWeek(clsDate& date)
	{
		for (short i = 1; i <= 7; i++)
		{
			date = AddOneDay(date);
		}
		return date;
	}
	void IncreaseDateByOneWeek()
	{
		IncreaseDateByOneWeek(*this);
	}
	static int GetDiffrenceInDays(clsDate Date1, clsDate Date2, bool InludingEndDay)
	{
		int days = 0;
		while (IsDate1LessToDate2(Date1, Date2))
		{
			days++;
			Date1 = AddOneDay(Date1);
		}
		return InludingEndDay ? ++days : days;
	}
	int GetDiffrenceInDays(clsDate Date2, bool InludingEndDay)
	{
		return GetDiffrenceInDays(*this, Date2, InludingEndDay);
	}
	static int CalculateMyAgeInDays(clsDate Date1)
	{
		int days = 0;
		clsDate Date2;
		while (IsDate1LessToDate2(Date1, Date2))
		{
			days++;
			Date1 = AddOneDay(Date1);
		}
		return days;
	}
	int  CalculateMyAgeInDays()
	{
		return CalculateMyAgeInDays(*this);
	}
	static void PrintCalenderMonth(short month, short year)
	{
		cout << "\n_______________" << MonthName(month) << "___________________\n\n";
		cout << "  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n";
		short d = DayOfWeekOrder(month, year, 1);
		short i;
		for (i = 0; i < d; i++)
		{
			printf("     ");
		}
		short NumberOfDays = NumberOfDaysInMonth(month, year);
		for (short j = 1; j <= NumberOfDays; j++)
		{
			printf("%5d", j);
			if (++i == 7)
			{
				i = 0;
				printf("\n");
			}
		}
		cout << "\n_____________________________________\n";
	}
	void PrintCalenderMonth()
	{
		PrintCalenderMonth(_month, _year);
	}
	static void PrintCalenderYear(short year)
	{
		cout << "\n_____________________________________\n\n";
		printf("        Calender - %d", year);
		cout << "\n_____________________________________\n\n";
		for (short month = 1; month <= 12; month++)
		{
			PrintCalenderMonth(month, year);
			cout << endl;
		}
	}
	void PrintCalenderYear()
	{
		PrintCalenderYear(_year);
	}
	static bool IsValidDate(clsDate date)
	{
		return !((date.day < 1 || date.day > NumberOfDaysInMonth(date.month, date.year)) ||
			(date.month < 1 || date.month > 12));
	}
	bool IsValidDate()
	{
		return IsValidDate(*this);
	}
	static bool IsDate1BeforDate2(clsDate date1, clsDate date2)
	{
		return (date1.year < date2.year) ? true : ((date1.year == date2.year) ? (date1.month < date2.month ? true :
			(date1.month == date2.month ? (date1.day < date2.day ? true : false) : false)) : false);
	}
	bool IsDateBeforDate2(clsDate date2)
	{
		return IsDate1BeforDate2(*this, date2);
	}
	static bool IsDate1EqualToDate2(clsDate date1, clsDate date2)
	{
		return (date1.year == date2.year) ? ((date1.month == date2.month) ? (date1.day == date2.day) ? true : false : false) : false;
	}
	bool IsDateEqualToDate2(clsDate Date2)
	{
		return IsDate1EqualToDate2(*this, Date2);
	}
	static bool IsDate1AfterEqualDate2(clsDate date1, clsDate date2)
	{
		return (!IsDate1BeforDate2(date1, date2) && !IsDate1EqualToDate2(date1, date2));
	}
	bool IsDateAfterEqualDate2(clsDate date2)
	{
		return (!IsDate1BeforDate2(*this, date2) && !IsDate1EqualToDate2(*this, date2));
	}
	static short NumberOfDaysInYear(short Year)
	{
		return IsLeapYear(Year) ? 366 : 365;
	}
	short NumberOfDaysInYear()
	{
		return NumberOfDaysInYear(_year);
	}
	static short NumberOfHoursInYear(short Year)
	{
		return NumberOfDaysInYear(Year) * 24;
	}
	short NumberOfHoursInYear()
	{
		return NumberOfHoursInYear(_year);
	}
	static int NumberOfMinutesInYear(short Year)
	{
		return NumberOfHoursInYear(Year) * 60;
	}
	int NumberOfMinutesInYear()
	{
		return NumberOfMinutesInYear(_year);
	}
	static int NumberOfSecondsInYear(short Year)
	{
		return NumberOfMinutesInYear(Year) * 60;
	}
	int NumberOfSecondsInYear()
	{
		return NumberOfSecondsInYear(_year);
	}
	enum enDaysOfMonth
	{
		enJanuary = 31, enMarch = 31, enApril = 30, enMay = 31, enJune = 30, enJuly = 31, enAugust = 31,
		enSeptember = 30, enOctober = 31, enNovember = 30, enDecember = 31
	};
	static short CheckMonth(short Month, short Year)
	{
		if (Month < 1 || Month > 12)
		{
			return 0;
		}
		switch (Month)
		{
		case 1:
			return enDaysOfMonth::enJanuary;
		case 2:
			return IsLeapYear(Year) ? 29 : 28;
		case 3:
			return enDaysOfMonth::enMarch;
		case 4:
			return enDaysOfMonth::enApril;
		case 5:
			return enDaysOfMonth::enMay;
		case 6:
			return enDaysOfMonth::enJune;
		case 7:
			return enDaysOfMonth::enJuly;
		case 8:
			return enDaysOfMonth::enAugust;
		case 9:
			return enDaysOfMonth::enDecember;
		case 10:
			return enDaysOfMonth::enOctober;
		case 11:
			return enDaysOfMonth::enNovember;
		case 12:
			return enDaysOfMonth::enDecember;
		}

	}
	short CheckMonth()
	{
		return  CheckMonth(_month, _year);
	}
	static short NumberOfHoursInMonth(short Month, short Year)
	{
		return NumberOfDaysInMonth(Month, Year) * 24;
	}
	short NumberOfHoursInMonth()
	{
		return NumberOfHoursInMonth(_month, _year);
	}
	static int NumberOfMinutesInMonth(short Month, short Year)
	{
		return NumberOfHoursInMonth(Month, Year) * 60;
	}
	int NumberOfMinutesInMonth()
	{
		return NumberOfMinutesInMonth(_month, _year);
	}
	static int NumberOfSecondsInMonth(short Month, short Year)
	{
		return NumberOfMinutesInMonth(Month, Year) * 60;
	}
	int NumberOfSecondsInMonth()
	{
		NumberOfSecondsInMonth(_month, _year);
	}
	enum EnCompare { before = -1, Equal = 0, After = 1 };
	static EnCompare CompareDate(clsDate date1, clsDate date2)
	{
		if (IsDate1BeforDate2(date1, date2))
			return EnCompare::before;
		if (IsDate1AfterEqualDate2(date1, date2))
			return EnCompare::After;
		return EnCompare::Equal;
	}
};


