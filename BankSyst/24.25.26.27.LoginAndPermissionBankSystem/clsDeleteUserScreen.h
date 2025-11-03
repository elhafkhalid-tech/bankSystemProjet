#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
class clsDeleteUserScreen : protected clsScreen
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
public:
	
	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader(" Delete User Screen ");
		cout << "\nEnter Username to delete? : ";
		string Username = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(Username))
		{
			cout << "\nUsername not found! try again? : ";
			Username = clsInputValidate::ReadString();
		}
		clsUser user = clsUser::Find(Username);
		_Print(user);
		cout << "\nDelete Screen ";
		cout << "\n------------------";
		char answer = 'n';
		cout << "\nAre you sure you want to delete this user? : ";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			if (user.Delete())
			{
				cout << "\nUser Delete succesfuly ";
				_Print(user);
			}
			else
			{
				cout << "\nError user was not delete ";
			}
		}
	}

};

