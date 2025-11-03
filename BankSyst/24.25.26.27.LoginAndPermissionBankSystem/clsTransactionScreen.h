#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithDrawSceen.h"
#include "clsBalanceScreen.h"
class clsTransactionScreen : protected clsScreen
{
private:
	enum enTransactionMenuOption {
		enDepositScreen = 1, enWithDrawScreen = 2, enTotalBalance = 3 , ShowenMainMenu = 4
	};
	static short _ReadTransactionOption()
	{
		cout << "\nChoos what do you want to do? [1 to 4] : ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 4, "Enter Number between 1 to 4 ? : ");
		return Choice;
	}
	static void _GoBackToTransactionMenu()
	{
		cout << "\nPress any key to go back to Transaction Menu.... : ";
		system("pause>0");
		ShowTransactionMenu();
	}
	static void _PerfomTransactionMenuOption(enTransactionMenuOption Option)
	{
		switch (Option)
		{
		case clsTransactionScreen::enTransactionMenuOption::enDepositScreen:
		{
			system("cls");
			_ShowDepsitScreen();
			_GoBackToTransactionMenu();
			break;
		}
		case clsTransactionScreen::enTransactionMenuOption::enWithDrawScreen:
		{
			system("cls");
			_ShowWithDrawScreen();
			_GoBackToTransactionMenu();
			break;
		}
		case clsTransactionScreen::enTransactionMenuOption::enTotalBalance:
		{
			system("cls");
			_ShowToTalBalanceScreen();
			_GoBackToTransactionMenu();
			break;
		}
		case clsTransactionScreen::enTransactionMenuOption::ShowenMainMenu:
		{
			
		}
		}
	}
	static void _ShowDepsitScreen()
	{
		clsDepositScreen::ShowDepositScreen();
	}
	static void _ShowWithDrawScreen()
	{
		clsWithDrawSceen::ShowWithDrawtScreen();
	}
	static void _ShowToTalBalanceScreen()
	{
		clsBalanceScreen::ShowBalanceList();
	}
public:
	static void ShowTransactionMenu()
	{
		if (!CheckAccessDeniedMessage(clsUser::enPermissions::pTransactionClient))
		{
			return;
		}
		system("cls");
		_DrawScreenHeader("Transaction Screen");
		cout << "\n============================================================================";
		cout << "\n\t\t\t\t Transaction Menu";
		cout << "\n============================================================================";
		cout << "\n[1] Deposit Client ";
		cout << "\n[2] WithDraw Client ";
		cout << "\n[3] Total Balabce ";
		cout << "\n[4] MainMenu ";
		cout << "\n============================================================================";
		_PerfomTransactionMenuOption((enTransactionMenuOption)_ReadTransactionOption());
	}
};

