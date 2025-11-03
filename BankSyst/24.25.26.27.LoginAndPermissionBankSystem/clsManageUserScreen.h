#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUserList.h"
#include "clsAddNewUser.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
class clsManageUserScreen : protected clsScreen
{
private:
	enum enManageUserMenuOption {
		enListUser = 1, enAddNewUser = 2,
		enDeleteUser = 3, enUpdateUser = 4, enFindUser = 5, enMainMenu = 6
	};
	static short _ReadManageUserOption()
	{
		cout << "\nChoos what do you want to do? [1 to 6] : ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number between 1 to 6 ? : ");
		return Choice;
	}
	static void _GoBackToManageUserMenu()
	{
		cout << "\nPress any key to go back Manage User Menu.... : ";
		system("pause>0");
		ShowManageUserScreen();
	}
	static void _PerformManageUserMenuOption(enManageUserMenuOption Option)
	{
		switch (Option)
		{
		case enManageUserMenuOption::enListUser:
		{
			system("cls");
			//cout << "Message";
			_ShowManageUserList();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUserMenuOption::enAddNewUser:
		{
			system("cls");
			_ShowAddNewManageUser();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUserMenuOption::enDeleteUser:
		{
			system("cls");
			_ShowDeleteManageUser();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUserMenuOption::enUpdateUser:
		{
			system("cls");
			_ShowUpdateManageUser();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUserMenuOption::enFindUser:
		{
			system("cls");
			_ShowFindManageUser();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUserMenuOption::enMainMenu:
		{
			
		}
		}
	}
	static void _ShowManageUserList()
	{
		clsUserList::ShowUserList();
	}
	static void _ShowAddNewManageUser()
	{
		clsAddNewUser::ShowAddNewUerScreen();
	}
	static void _ShowDeleteManageUser()
	{
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}
	static void _ShowUpdateManageUser()
	{
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}
	static void _ShowFindManageUser()
	{
		clsFindUserScreen::ShowFindUserScreen();
	}
public:
	static void ShowManageUserScreen()
	{
		if (!CheckAccessDeniedMessage(clsUser::enPermissions::pManageUser))
		{
			return;
		}
		system("cls");
		_DrawScreenHeader("Manage User Screen");
		cout << "\n============================================================================";
		cout << "\n\t\t\t\t Manage User Menu";
		cout << "\n============================================================================";
		cout << "\n[1] Users List ";
		cout << "\n[2] Add New User ";
		cout << "\n[3] Delete User ";
		cout << "\n[4] Update User ";
		cout << "\n[5] Find User ";
		cout << "\n[6] MainMenu ";
		cout << "\n============================================================================";
		_PerformManageUserMenuOption((enManageUserMenuOption)_ReadManageUserOption());
	}
};

