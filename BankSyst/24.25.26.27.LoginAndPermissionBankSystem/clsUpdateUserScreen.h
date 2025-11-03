#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
class clsUpdateUserScreen : protected clsScreen
{
private:
	static void _Print(clsUser user)
	{
		cout << "\nUser card ";
		cout << "\n-------------------------------------";
		cout << "\nUsername : " << user.Username();
		cout << "\nFirstname : " << user.firstname;
		cout << "\nLastname : " << user.lastname;
		cout << "\nEmail : " << user.email;
		cout << "\nPhone : " << user.phone;
		cout << "\nPassword: " << user.password;
		cout << "\nPermission : " << user.permission;
		cout << "\n-------------------------------------\n";
	}
	static void _ReadUserInfo(clsUser& user)
	{
		cout << "\nEnter firstname? : ";
		user.firstname = clsInputValidate::ReadString();
		cout << "Enter lastname? : ";
		user.lastname = clsInputValidate::ReadString();
		cout << "Enter email? : ";
		user.email = clsInputValidate::ReadString();
		cout << "Enter phone? : ";
		user.phone = clsInputValidate::ReadString();
		cout << "Enter password? : ";
		user.password = clsInputValidate::ReadString();
		cout << "Enter permission? : ";
		user.permission = _ReadPermissions();
	}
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
public:
	static void ShowUpdateUserScreen()
	{
		_DrawScreenHeader(" Update User Screen ");
		cout << "\nEnter Username to update? : ";
		string Username = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(Username))
		{
			cout << "\nUsername Not found! try again? : ";
			Username = clsInputValidate::ReadString();
		}
		clsUser user = clsUser::Find(Username);
		_Print(user);
		cout << "\nUpdate screen ";
		cout << "\n------------------------";
		_ReadUserInfo(user);
		clsUser::enSaveResult SaveResult;
		SaveResult = user.Save();
		switch (SaveResult)
		{
		case clsUser::enSaveResult::svSucceeded:
		{
			cout << "\nUser Update succesfuly ";
			_Print(user);
			break;
		}
		case clsUser::enSaveResult::svEmptyObject:
		{
			cout << "\nUser not update because it's empty ";
			break;
		}
		}
	}
};

