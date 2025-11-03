#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
class clsAddNewUser : protected clsScreen
{
private:
	static short _ReadPermissions()
	{
		short Permissions = 0;
		char answer = 'n';
		cout << "\nDo you to give full acess? : ";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			return Permissions = clsUser::enPermissions::pAll;
		}
		cout << "\nDo you to give access to : ";
		cout << "\nShow client list? y/n : ";
		cin >> answer;
		if (tolower(answer) == 'y')
			Permissions += clsUser::enPermissions::pListClient;
		cout << "\nAdd New client? y/n : ";
		cin >> answer;
		if (tolower(answer) == 'y')
			Permissions += clsUser::enPermissions::pAddClient;
		cout << "\nDelete client? y/n : ";
		cin >> answer;
		if (tolower(answer) == 'y')
			Permissions += clsUser::enPermissions::pDeleteClient;
		cout << "\nUpdate client? y/n : ";
		cin >> answer;
		if (tolower(answer) == 'y')
			Permissions += clsUser::enPermissions::pUpdateClient;
		cout << "\nFind client? y/n : ";
		cin >> answer;
		if (tolower(answer) == 'y')
			Permissions += clsUser::enPermissions::pFindClient;
		cout << "\nTransactions? y/n : ";
		cin >> answer;
		if (tolower(answer) == 'y')
			Permissions += clsUser::enPermissions::pTransactionClient;
		cout << "\nManage User? y/n : ";
		cin >> answer;
		if (tolower(answer) == 'y')
			Permissions += clsUser::enPermissions::pManageUser;
		return Permissions;
	}
	static void _ReadNewUser(clsUser& user)
	{
		cout << "\nEnter firstname? : ";
		user.firstname = clsInputValidate::ReadString();
		cout << "\nEnter lastname? : ";
		user.lastname = clsInputValidate::ReadString();
		cout << "\nEnter email? : ";
		user.email = clsInputValidate::ReadString();
		cout << "\nEnter phone? : ";
		user.phone = clsInputValidate::ReadString();
		cout << "\nEnter password? : ";
		user.password = clsInputValidate::ReadString();
		cout << "\nEnter permission? : ";
		user.permission = clsAddNewUser::_ReadPermissions();
	}
	static void _PrintUser(clsUser user)
	{
		cout << "\nUser card : ";
		cout << "\n--------------------------------";
		cout << "\nFirstname : " << user.firstname;
		cout << "\nLastname : " << user.lastname;
		cout << "\nFullName : " << user.Fullname();
		cout << "\nEmail : " << user.email;
		cout << "\nPhone : " << user.phone;
		cout << "\nUsername : " << user.Username();
		cout << "\nPassword : " << user.password;
		cout << "\nPermission : " << user.permission;
		cout << "\n--------------------------------";
	}
public:
	static short ReadPermission()
	{
		return  _ReadPermissions();
	}
	static void ShowAddNewUerScreen()
	{
		string title = " Add New User Screen ";
		_DrawScreenHeader(title);
		string Username = "";
		cout << "\nEnter username to add? : ";
		Username = clsInputValidate::ReadString();
		while (clsUser::IsUserExist(Username))
		{
			cout << "\nUsername already exist! try another one? : ";
			Username = clsInputValidate::ReadString();
		}
		clsUser NewUser = clsUser::GetAddNewUserObject(Username);
		cout << "\nAddNew User Screen  ";
		cout << "\n----------------------";
		_ReadNewUser(NewUser);
		clsUser::enSaveResult SaveResult;
		SaveResult = NewUser.Save();
		switch (SaveResult)
		{
		case clsUser::enSaveResult::svSucceeded:
		{
			cout << "\nObject add succesfuly ";
			_PrintUser(NewUser);
			break;
		}
		case clsUser::enSaveResult::svEmptyObject:
		{
			cout << "\nError Username was not add because it's empty";
			break;
		}
		case clsUser::svFaildUserExist:
		{
			cout << "\nError Username was not add because is used";
			break;
		}
		}
	}
};


