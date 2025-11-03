#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientList.h"
#include "clsDeleteClient.h"
#include "clsUpdateClient.h"
#include "clsFindClient.h"
#include "clsTransactionScreen.h"
#include "clsManageUserScreen.h"
#include "Global.h"
class clsMainScreen : protected clsScreen
{
private:
	enum enMainMenuOption {
		enListClient = 1, enAddNewClient = 2, enDeleteClient = 3, enUpdateClient = 4,
		enFindClient = 5, enShowTransactionMenu = 6, enManageUser = 7, enLogOut = 8
	};
	static short _ReadMainMenuOption()
	{
		cout << "\nChoos what do you want to do? [1 to 8] : ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 8,"Enter Number between 1 to 8? : ");
		return Choice;
	}
	static void _GoBackToMainMenu()
	{
		cout << "\nPress any key to go back to menu.... : ";
		system("pause>0");
		ShowMainMenu();
	}
	static void _PerfomMainMenuOption(enMainMenuOption Option)
	{
		switch (Option)
		{
		case clsMainScreen::enMainMenuOption::enListClient:
		{
			system("cls");
			_ShowClientList();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::enMainMenuOption::enAddNewClient:
		{
			system("cls");
			_ShowAddNewClient();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::enMainMenuOption::enDeleteClient:
		{
			system("cls");
			_ShowDeleteClient();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::enMainMenuOption::enUpdateClient:
		{
			system("cls");
			_ShowUpdateClient();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::enMainMenuOption::enFindClient:
		{
			system("cls");
			_ShowFinClient();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::enMainMenuOption::enShowTransactionMenu:
		{
			system("cls");
			_ShowTransactionMenu();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::enMainMenuOption::enManageUser:
		{
			system("cls");
			_ShowManageUsers();
			_GoBackToMainMenu();
			break;
		}
		case clsMainScreen::enMainMenuOption::enLogOut:
		{
			system("cls");
			_LogOut();
			break;
		}
		}
	}
	static void _ShowClientList()
	{
		clsClientListScreen::ShowClientList();
	}
	static void _ShowAddNewClient()
	{
		clsAddNewClientList::ShowAddNewClient();
	}
	static void _ShowDeleteClient()
	{
		clsDeleteClient::ShowDeleteClient();
	}
	static void _ShowUpdateClient()
	{
		clsUpdateClient::ShowUpdateDeleteClient();
	}
	static void _ShowFinClient()
	{
		clsFindClient::ShowFindClient();
	}
	static void _ShowTransactionMenu()
	{
		clsTransactionScreen::ShowTransactionMenu();
	}
	static void _ShowManageUsers()
	{
		clsManageUserScreen::ShowManageUserScreen();
	}
	static void _LogOut()
	{
		CurentUser = clsUser::Find("", "");
		//clsLoginScreen::ShowLoginScreen();
	}
public:
	static void ShowMainMenu()
	{
		system("cls");
		_DrawScreenHeader("Main Screen");
		cout << "\n============================================================================";
		cout << "\n\t\t\t\t Main Menu";
		cout << "\n============================================================================";
		cout << "\n[1] Show Client List ";
		cout << "\n[2] Add New List ";
		cout << "\n[3] Delete Client ";
		cout << "\n[4] Update Client Info ";
		cout << "\n[5] Find Client ";
		cout << "\n[6] Transaction ";
		cout << "\n[7] Manage Users ";
		cout << "\n[8] LogOut ";
		cout << "\n============================================================================";
		_PerfomMainMenuOption((enMainMenuOption)_ReadMainMenuOption());
	}
};

