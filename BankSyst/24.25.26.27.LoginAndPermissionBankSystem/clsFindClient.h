#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"
class clsFindClient : protected clsScreen
{
private:
	static void _Print(clsBankClient client)
	{
		cout << "\n\nClient card : ";
		cout << "\n--------------------------------";
		cout << "\nFirstname : " << client.firstname;
		cout << "\nLastname : " << client.lastname;
		cout << "\nFullName : " << client.Fullname();
		cout << "\nEmail : " << client.email;
		cout << "\nPhone : " << client.phone;
		cout << "\nAcountNumber : " << client.AcountNumber();
		cout << "\nPincode : " << client.pincode;
		cout << "\nBalance : " << client.balance;
		cout << "\n--------------------------------";
	}
public:
	static void ShowFindClient()
	{
		if (!CheckAccessDeniedMessage(clsUser::enPermissions::pFindClient))
		{
			return;
		}
		_DrawScreenHeader(" Find Client Screen ");
		string AcountNumber = "";
		cout << "\Enter Acount To Find? : ";
		AcountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AcountNumber))
		{
			cout << "\nAcount Not exist! try again? : ";
			AcountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AcountNumber);
		cout << "\n\nClient found : ";
		_Print(Client);
	}
};

