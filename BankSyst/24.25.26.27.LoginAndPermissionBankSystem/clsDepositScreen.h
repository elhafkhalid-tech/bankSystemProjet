#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
class clsDepositScreen : protected clsScreen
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
	static void ShowDepositScreen()
	{
		_DrawScreenHeader(" Deposit Screen ");
		string AcountNumber = "";
		cout << "\nEnter Acount Number? : ";
		AcountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AcountNumber))
		{
			cout << "\nAcount Not found! try again? : ";
			AcountNumber = clsInputValidate::ReadString();
		}
		clsBankClient client = clsBankClient::Find(AcountNumber);
		_Print(client);
		double Amount = 0;
		cout << "\nEnter Deposit Amount? : ";
		Amount = clsInputValidate::ReadDblNumber();
		char answer = 'n';
		cout << "\nAre you sure you want to perform this transaction? : ";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			client.Deposit(Amount);
			cout << "\nAmount Deposited Successfully.\n";
			cout << "\nNew Balance Is: " << client.balance;
		}
		else
		{
			cout << "\nOperation was cancelled.\n";
		}
	}
};

