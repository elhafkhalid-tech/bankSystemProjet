#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
class clsDeleteClient : protected clsScreen
{
private:
	static void _Print(clsBankClient client)
	{
		cout << "\nClient card ";
		cout << "\-------------------------------------";
		cout << "\nAcount Number : " << client.AcountNumber();
		cout << "\nFirstname : " << client.firstname;
		cout << "\nLastname : " << client.lastname;
		cout << "\nEmail : " << client.email;
		cout << "\nPhone : " << client.phone;
		cout << "\nPincode : " << client.pincode;
		cout << "\nBalance : " << client.balance;
		cout << "\-------------------------------------";
	}
public:
	static void ShowDeleteClient()
	{
		if (!CheckAccessDeniedMessage(clsUser::enPermissions::pDeleteClient))
		{
			return;
		}
		string title = "Delete client Screen";
		_DrawScreenHeader(title);
		string AcountNumber = "";
		cout << "\nEnter acount to delete? : ";
		AcountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AcountNumber))
		{
			cout << "\nAcount not exist! enter anothe one? : ";
			AcountNumber = clsInputValidate::ReadString();
		}
		clsBankClient client = clsBankClient::Find(AcountNumber);
		_Print(client);
		char answer = 'n';
		cout << "\nAre you sur want to delete this client? : ";
		cin >> answer;
		if (toupper(answer) == 'Y')
		{
			if (client.Delete())
			{
				cout << "\nClient delete succefuly :-) ";
				_Print(client);
			}
			else
			{
				cout << "\nErrod client was not delete\n";
			}
		}
	}
};

