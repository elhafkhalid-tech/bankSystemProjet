#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"
class clsUpdateClient : protected clsScreen
{
private:
	static void _Print(clsBankClient client)
	{
		cout << "\nClient card \n";
		cout << "\-------------------------------------";
		cout << "\nAcount Number : " << client.AcountNumber();
		cout << "\nFirstname : " << client.firstname;
		cout << "\nLastname : " << client.lastname;
		cout << "\nEmail : " << client.email;
		cout << "\nPhone : " << client.phone;
		cout << "\nPincode : " << client.pincode;
		cout << "\nBalance : " << client.balance;
		cout << "\n-------------------------------------\n";
	}
	static void _ReadClientInfo(clsBankClient &client)
	{
		cout << "\nEnter firstname? : ";
		client.firstname = clsInputValidate::ReadString();
		cout << "Enter lastname? : ";
		client.lastname = clsInputValidate::ReadString();
		cout << "Enter email? : ";
		client.email = clsInputValidate::ReadString();
		cout << "Enter phone? : ";
		client.phone = clsInputValidate::ReadString();
		cout << "Enter pincode? : ";
		client.pincode = clsInputValidate::ReadString();
		cout << "Enter balance? : ";
		client.balance = clsInputValidate::ReadFloatNumber();
	}
public:
	static void ShowUpdateDeleteClient()
	{
		if (!CheckAccessDeniedMessage(clsUser::enPermissions::pUpdateClient))
		{
			return;
		}
		_DrawScreenHeader(" Update Client Screen ");
		string AcountNumber = "";
		cout << "\nEnter Aocunt to update? : ";
		AcountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AcountNumber))
		{
			cout << "\nAcount Not found, enter another one? : ";
			AcountNumber = clsInputValidate::ReadString();
		}
		clsBankClient client = clsBankClient::Find(AcountNumber);
		_Print(client);
		cout << "\nUpdate client ";
		cout << "\n\n--------------------";
		_ReadClientInfo(client);
		clsBankClient::enSaveResult SaveResult;
		SaveResult = client.Save();
		switch (SaveResult)
		{
		case clsBankClient::enSaveResult::svSucceeded:
		{
			cout << "\nClient update succesfuly ";
			_Print(client);
			break;
		}
		case clsBankClient::enSaveResult::svEmptyObject:
		{
			cout << "\nClient not update because it's empty ";
		}
		}
	}
};

