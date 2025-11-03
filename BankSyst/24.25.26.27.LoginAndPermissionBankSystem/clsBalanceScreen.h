#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include <iomanip>
#include "clsUtil.h"
class clsBalanceScreen : protected clsScreen
{
private :
	static void _PrintClientBalance(clsBankClient client)
	{
		cout << "| " << setw(13) << left << client.AcountNumber();
		cout << "| " << setw(30) << left << client.Fullname();
		cout << "| " << setw(13) << left << client.balance;
	}
	static void _BalanceList(vector <clsBankClient> Vclient)
	{
		cout << "-------------------------------------------------------------------------------\n";
		cout << "| " << setw(13) << left << "Acount Number";
		cout << "| " << setw(30) << left << "Client Name ";
		cout << "| " << setw(13) << left << "Balance";
		cout << "\n-------------------------------------------------------------------------------\n";
		double Balance = 0;
		for (clsBankClient client : Vclient)
		{
			_PrintClientBalance(client);
			Balance = Balance + client.balance;
			cout << endl;
		}
		cout << "\n-------------------------------------------------------------------------------\n";
		
	}
public:
	
	static void ShowBalanceList()
	{
		vector <clsBankClient> Vclient = clsBankClient::GetClientsList();
		_DrawScreenHeader(" Balances List Screen ", to_string(Vclient.size()) + " client (s) ");
		_BalanceList(Vclient);
		double ToTalBalances = clsBankClient::GetTotalBalance();
		cout << "\n\t\t\t\t\tToTal Balance : " << ToTalBalances << endl;
		cout << "\n\t\t\t\t\t" << clsUtil::NumberToText(ToTalBalances) << endl;
	}
};

