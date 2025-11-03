#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
class clsWithDrawSceen : protected clsScreen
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
	static void ShowWithDrawtScreen()
	{
		_DrawScreenHeader(" WithDraw Screen ");
		string AcNumber = "";
		cout << "\nEnter AcountNumber? : ";
		AcNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AcNumber))
		{
			cout << "\nAcountNumber not found! try again? : ";
			AcNumber = clsInputValidate::ReadString();
		}
		clsBankClient client = clsBankClient::Find(AcNumber);
		_Print(client);
		cout << "\nPlease enter Withdraw amount? : ";
		double Amount = clsInputValidate::ReadDblNumber();
		char answer = 'n';
		cout << "\nAre you sure you want to do this transaction? : ";
		cin >> answer;
		if (toupper(answer) == 'Y')
		{
			if (client.WhithDraw(Amount))
			{
				cout << "\nWithDraw Amount done succesfuly ";
				cout << "\nThe New balance is : " << client.balance << endl;
			}
			else
			{
				cout << "\nCannot withDraw, insufecient balance ";
				cout << "\nYour balance is : " << client.balance << endl;
			}
		}
		else
		{
			cout << "\nThe withdraw was Cancelled ";
		}
    };
};
