#pragma once
#include <iostream>
#include "clsScreen.h"
#include "Global.h"
#include "clsUser.h"
#include "clsMainScreen.h"

class clsLoginScreen : protected clsScreen
{
private:
	static void _Login()
	{

		bool LoginFaild = false;
		do
		{
			if (LoginFaild)
			{
				cout << "\nInvalid Username/Password ";
			}
			string Username, Password;
			cout << "\nEnter Username? : ";
			cin >> Username;
			cout << "\nEnter Password? : ";
			cin >> Password;
			CurentUser = clsUser::Find(Username, Password);
			LoginFaild = CurentUser.IsEmpty();
		} while (LoginFaild);
		  clsMainScreen::ShowMainMenu();
	}
public:
	static void ShowLoginScreen()
	{
		_DrawScreenHeader("Login Screen ");
		_Login();
	}
};

