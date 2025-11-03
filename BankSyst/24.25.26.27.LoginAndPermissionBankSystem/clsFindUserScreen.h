#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
class clsFindUserScreen : protected clsScreen
{
	static void _Print(clsUser user)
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
	static void ShowFindUserScreen()
	{
		_DrawScreenHeader(" Find User Screen ");
		cout << "\nEnter Username to find? : ";
		string Username = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(Username))
		{
			cout << "\nUser not found! try again? : ";
			Username = clsInputValidate::ReadString();
		}
		clsUser user = clsUser::Find(Username);
		cout << "\nFind user screen ";
		cout << "\n-------------";
		if (!user.IsEmpty())
		{
			cout << "\n\nUser found : ";
			_Print(user);
		}
		else
		{
			cout << "\nUser not found! ";
		}
	}
};

