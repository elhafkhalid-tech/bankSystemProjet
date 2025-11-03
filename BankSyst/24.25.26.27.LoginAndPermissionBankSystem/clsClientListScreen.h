#pragma once
#include <iostream>
#include "clsBankClient.h"
#include <string>
class clsClientListScreen : protected clsScreen
{
private:
		static void _PrintClientRecord(clsBankClient client)
		{
			cout << "| " << left << setw(15) << client.AcountNumber();
			cout << "| " << left << setw(20) << client.Fullname();
			cout << "| " << left << setw(12) << client.phone;
			cout << "| " << left << setw(20) << client.email;
			cout << "| " << left << setw(10) << client.pincode;
			cout << "| " << left << setw(12) << client.balance;
		}

public:
	static void ShowClientList()
	{
		
		if (!CheckAccessDeniedMessage(clsUser::enPermissions::pListClient))
		{
			return;
		}
		vector <clsBankClient> Vclient = clsBankClient::GetClientsList();
		string title = "client list screen";
		string subtitle = to_string(Vclient.size()) + " Client (s) ";
		_DrawScreenHeader(title, subtitle);
		cout << "\n-------------------------------------------------------------------------------------------------\n";
		cout << "| " << left << setw(15) << "AcountNumber";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Pincode";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n-------------------------------------------------------------------------------------------------\n";
		if (Vclient.size() == 0)
			cout << "\n\t\t\t\t No Clients Available In the System!\n";
		else
		{
			for (clsBankClient client : Vclient)
			{
				_PrintClientRecord(client);
				cout << endl;
			}
		}
		cout << "\n-------------------------------------------------------------------------------------------------\n";
	}
};

