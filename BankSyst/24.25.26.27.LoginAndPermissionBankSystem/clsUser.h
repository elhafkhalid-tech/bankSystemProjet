#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "clsPerson.h"
#include "clsString.h"

class clsUser : public clsPerson
{
private:
	enum enMode { enEmptyMode = 0, enUpdateMode = 1, enAddNewMode = 2 };
	enMode _Mode;
	string _Username;
	string _Password;
	int _Permission;
	bool _MarkForDelete = false;
	static clsUser _ConvertLineToUserObject(string line)
	{
		vector <string> vUser = clsString::Split(line,"/*/");
		return clsUser(enMode::enUpdateMode, vUser[0], vUser[1], vUser[2], 
			    vUser[3], vUser[4], vUser[5], stod(vUser[6]));
	}
	static string _ConverUserObjectToLine(clsUser User, string Seperator = "/*/")
	{

		string stClientRecord = "";
		stClientRecord += User.firstname + Seperator;
		stClientRecord += User.lastname + Seperator;
		stClientRecord += User.email + Seperator;
		stClientRecord += User.phone + Seperator;
		stClientRecord += User.Username() + Seperator;
		stClientRecord += User.password + Seperator;
		stClientRecord += to_string(User.permission);

		return stClientRecord;

	}
	static vector <clsUser> _LoadUsersDataFromFile()
	{

		vector <clsUser> vUsers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsUser Client = _ConvertLineToUserObject(Line);

				vUsers.push_back(Client);
			}

			MyFile.close();

		}

		return vUsers;

	}
	static void _SaveDataUserToFile(vector <clsUser> vUsers)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsUser C : vUsers)
			{
				if (C.MarkForDelete() == false)
				{
					DataLine = _ConverUserObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}

			MyFile.close();

		}

	}
	void _AddUserDataToFile(string S)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::out | ios::app);
		if (Myfile.is_open())
		{
			Myfile << S << endl;
			Myfile.close();
		}
	}
	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::enEmptyMode, "", "", "", "", "", "", 0);
	}
	void _Update()
	{
		vector <clsUser> _vClients;
		_vClients = _LoadUsersDataFromFile();

		for (clsUser& C : _vClients)
		{
			if (C.Username() == Username())
			{
				C = *this;
				break;
			}

		}
		_SaveDataUserToFile(_vClients);
	}
	void _AddNew()
	{
		_AddUserDataToFile(_ConverUserObjectToLine(*this));
	}
public:
	clsUser(enMode Mode, string firstname, string lastname, string email, string phone, string username,
		string password, int permission) :clsPerson(firstname, lastname, email, phone)
	{
		_Mode = Mode;
		_Username = username;
		_Password = password;
		_Permission = permission;
	}
	string Fullname()
	{
		return firstname + " " + lastname;
	}
	bool MarkForDelete()
	{
		return _MarkForDelete;
	}
	void SetUsrename(string username)
	{
		_Username = username;
	}
	string Username()
	{
		return _Username;
	}
	__declspec(property(get = Username, put = SetUsername)) string username;
	void SetPassword(string password)
	{
		_Password = password;
	}
	string Password()
	{
		return _Password;
	}
	__declspec(property(get = Password, put = SetPassword)) string password;
	void SetPermission(int permission)
	{
		_Permission = permission;
	}
	int Permission()
	{
		return _Permission;
	}
	__declspec(property(get = Permission, put = SetPermission)) int permission;
	static clsUser Find(string Username)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);
		if (Myfile.is_open())
		{
			string line;
			while (getline(Myfile, line))
			{
				clsUser User = _ConvertLineToUserObject(line);
				if (User.username == Username)
				{
					Myfile.close();
					return User;	
				}
				
			}

		}
		return _GetEmptyUserObject();
	}
	static clsUser Find(string Username,string Password)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);
		if (Myfile.is_open())
		{
			string line;
			while (getline(Myfile, line))
			{
				clsUser User = _ConvertLineToUserObject(line);
				if (User.Username() == Username && User.Password() == Password)
				{
					Myfile.close();
					return User;
				}
			}

		}
		return _GetEmptyUserObject();
	}
	bool IsEmpty()
	{
		return _Mode == enMode::enEmptyMode;
	}
	static bool IsUserExist(string Username)
	{
		clsUser User = clsUser::Find(Username);
		return !(User.IsEmpty());
	}
	enum enSaveResult { svEmptyObject = 1, svSucceeded = 2, svFaildUserExist = 3 };
	enSaveResult Save()
	{

		switch (_Mode)
		{
		case enMode::enEmptyMode:
		{
			return enSaveResult::svEmptyObject;
		}
		case enMode::enUpdateMode:
		{
			_Update();
			return enSaveResult::svSucceeded;
			break;
		}
		case enMode::enAddNewMode:
		{
			if (clsUser::IsUserExist(_Username))
			{
				return enSaveResult::svFaildUserExist;
			}
			else
			{
				_AddNew();
				_Mode = enMode::enUpdateMode;
				return enSaveResult::svSucceeded;
			}
			break;
		}
		}

	}
	bool Delete()
	{
		vector <clsUser> _Vclient = _LoadUsersDataFromFile();
		for (clsUser& C : _Vclient)
		{
			if (C.Username() == _Username)
			{
				C._MarkForDelete = true;
				break;
			}
		}
		_SaveDataUserToFile(_Vclient);
		*this = _GetEmptyUserObject();
		return true;
	}
	static vector <clsUser> GetClientsList()
	{
		return _LoadUsersDataFromFile();
	}
	static clsUser GetAddNewUserObject(string Username)
	{
		return clsUser(enMode::enAddNewMode, "", "", "", "", Username, "", 0);
	}
	enum enPermissions {
		pAll = -1, pListClient = 1, pAddClient = 2, pDeleteClient = 4, pUpdateClient = 8,
		pFindClient = 16, pTransactionClient = 32, pManageUser = 64
	};
    bool IsUserFullAcess(short Permissions)
	{
		if (this->permission == enPermissions::pAll)
			return true;
		if ((Permissions & this->permission) == Permissions)
			return true;
		else
			return false;
	}
};

