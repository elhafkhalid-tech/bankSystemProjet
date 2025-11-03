#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "clsString.h"
#include "clsPerson.h"
class clsBankClient : public clsPerson
{
private:
	string _AcountNumber;
	string _Pincode;
	float _Balance;
	bool _MarkForDeelete = false;
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;
	static clsBankClient _ConvertLineToClientObject(string line)
	{
		vector <string> Vclient = clsString::Split(line, "/*/");
		return clsBankClient(enMode::UpdateMode, Vclient[0], Vclient[1], Vclient[2], Vclient[3], Vclient[4], Vclient[5],
			stod(Vclient[6]));
	}
	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "/*/")
	{

		string stClientRecord = "";
		stClientRecord += Client.firstname + Seperator;
		stClientRecord += Client.lastname + Seperator;
		stClientRecord += Client.email + Seperator;
		stClientRecord += Client.phone + Seperator;
		stClientRecord += Client.AcountNumber() + Seperator;
		stClientRecord += Client.pincode + Seperator;
		stClientRecord += to_string(Client.balance);

		return stClientRecord;

	}
	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	static void _SaveDataClientToFile(vector <clsBankClient> vClients)
	{

		fstream MyFile;
		MyFile.open("client.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsBankClient C : vClients)
			{
				if (C.MarkForDelete() == false)
				{
					DataLine = _ConverClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}

			MyFile.close();

		}

	}
	static vector <clsBankClient> _LoadClientsDataFromFile()
	{

		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("client.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsBankClient Client = _ConvertLineToClientObject(Line);

				vClients.push_back(Client);
			}

			MyFile.close();

		}

		return vClients;

	}
	void _Update()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.AcountNumber() == AcountNumber())
			{
				C = *this;
				break;
			}

		}

		_SaveDataClientToFile(_vClients);

	}
	void _AddClientDataToFile(string S)
	{
		fstream Myfile;
		Myfile.open("client.txt", ios::out | ios::app);
		if (Myfile.is_open())
		{
			Myfile << S << endl;
			Myfile.close();
		}
	}
	void _AddNew()
	{
		_AddClientDataToFile(_ConverClientObjectToLine(*this));
	}
public:
	clsBankClient(enMode Mode, string firstname, string lastname, string email, string phone,
		string AcountNumber, string pincode, float balance) : clsPerson(firstname, lastname, email, phone)
	{
		_Mode = Mode;
		_AcountNumber = AcountNumber;
		_Pincode = pincode;
		_Balance = balance;
	}
	string AcountNumber()
	{
		return _AcountNumber;
	}
	void SetPincode(string pincode)
	{
		_Pincode = pincode;
	}
	string Pincode()
	{
		return _Pincode;
	}
	__declspec(property(get = Pincode, put = SetPincode))string pincode;
	void SetBalance(float balance)
	{
		_Balance = balance;
	}
	float Balance()
	{
		return _Balance;
	}
	__declspec(property(get = Balance, put = SetBalance))float balance;
	bool MarkForDelete()
	{
		return _MarkForDeelete;
	}
	bool IsEmpty()
	{
		return _Mode == enMode::EmptyMode;
	}
	// No UI Related Code inside Object 
	/*void Print()
	{
		cout << "\nClient card : ";
		cout << "\n--------------------------------";
		cout << "\nFirstname : " << firstname;
		cout << "\nLastname : " << lastname;
		cout << "\nFullName : " << Fullname();
		cout << "\nEmail : " << email;
		cout << "\nPhone : " << phone;
		cout << "\nAcountNumber : " << _AcountNumber;
		cout << "\nPincode : " << _Pincode;
		cout << "\nBalance : " << _Balance;
		cout << "\n--------------------------------";
	}*/
	static clsBankClient Find(string AcountNumber)
	{
		fstream Myfile;
		Myfile.open("client.txt", ios::in);
		if (Myfile.is_open())
		{
			string line;
			while (getline(Myfile, line))
			{
				clsBankClient client = _ConvertLineToClientObject(line);
				if (client.AcountNumber() == AcountNumber)
				{
					Myfile.close();
					return client;
				}
			}
		}
		return _GetEmptyClientObject();
	}
	static clsBankClient Find(string AcountNumber, string Pincode)
	{
		fstream Myfile;
		Myfile.open("client.txt", ios::in);
		if (Myfile.is_open())
		{
			string line;
			while (getline(Myfile, line))
			{
				clsBankClient client = _ConvertLineToClientObject(line);
				if (client.AcountNumber() == AcountNumber && client.pincode == Pincode)
				{
					Myfile.close();
					return client;
				}
			}
		}
		return _GetEmptyClientObject();
	}
	static bool IsClientExist(string AcountNumber)
	{
		clsBankClient client = clsBankClient::Find(AcountNumber);
		return !(client.IsEmpty());
	}
	enum enSaveResult { svEmptyObject = 0, svSucceeded = 1, svFaildAcountExist = 2 };
	static clsBankClient GetAddNewClientObject(string AcountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AcountNumber, "", 0);
	}
	enSaveResult Save()
	{

		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			return enSaveResult::svEmptyObject;
		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResult::svSucceeded;
			break;
		}
		case enMode::AddNewMode:
		{
			if (clsBankClient::IsClientExist(_AcountNumber))
			{
				return enSaveResult::svFaildAcountExist;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResult::svSucceeded;
			}
			break;
		}
		}

	}
	bool Delete()
	{
		vector <clsBankClient> _Vclient = _LoadClientsDataFromFile();
		for (clsBankClient& C : _Vclient)
		{
			if (C.AcountNumber() == _AcountNumber)
			{
				C._MarkForDeelete = true;
				break;
			}
		}
		_SaveDataClientToFile(_Vclient);
		*this = _GetEmptyClientObject();
		return true;
	}
	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}
	static double GetTotalBalance()
	{
		vector <clsBankClient> Vclient = clsBankClient::GetClientsList();
		double TotalBalance = 0;
		for (clsBankClient client : Vclient)
		{
			TotalBalance += client.balance;
		}
		return TotalBalance;
	}
    void Deposit(double Amount)
	{
		 _Balance += Amount;
		 Save();
	}
	bool WhithDraw(double Amount)
	{
		if (Amount > _Balance)
		{
			return false;
		}
		else
		{
			_Balance -= Amount;
			Save();
			
		}
	}
	
};