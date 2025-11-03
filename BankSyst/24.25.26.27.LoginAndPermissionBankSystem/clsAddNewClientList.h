#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
class clsAddNewClientList : protected clsScreen 
{
private:
	static void _ReadNewClient(clsBankClient &Client)
	{
		cout << "\nEnter firstname? : ";
		Client.firstname = clsInputValidate::ReadString();
		cout << "\nEnter lastname? : ";
		Client.lastname = clsInputValidate::ReadString();
		cout << "\nEnter email? : ";
		Client.email = clsInputValidate::ReadString();
		cout << "\nEnter phone? : ";
		Client.phone = clsInputValidate::ReadString();
		cout << "\nEnter pincode? : ";
		Client.pincode = clsInputValidate::ReadString();
		cout << "\nEnter balance? : ";
		Client.balance = clsInputValidate::ReadFloatNumber();
	}
	static void _PrintClient(clsBankClient client)
	{
		cout << "\nClient card : ";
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
	static void ShowAddNewClient()
	{
		if (!CheckAccessDeniedMessage(clsUser::enPermissions::pAddClient))
		{
			return;
		}
		string title = " Add New Client Screen ";
		_DrawScreenHeader(title);
		string AcountNumber = "";
		cout << "\nEnter acountNumber to add? : ";
		AcountNumber = clsInputValidate::ReadString();
		while (clsBankClient::IsClientExist(AcountNumber))
		{
			cout << "\nAount already exist! try another one? : ";
			AcountNumber = clsInputValidate::ReadString();
		}
		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AcountNumber);
		cout << "\nAddNew Client Screen  ";
		cout << "\n----------------------";
		_ReadNewClient(NewClient);
		clsBankClient::enSaveResult SaveResult;
		SaveResult = NewClient.Save();
		switch (SaveResult)
		{
		case clsBankClient::enSaveResult::svSucceeded:
		{
			cout << "\nObject add succesfuly ";
			_PrintClient(NewClient);
			break;
		}
		case clsBankClient::enSaveResult::svEmptyObject:
		{
			cout << "\nError acount was not add because it's empty";
			break;
		}
		case clsBankClient::svFaildAcountExist:
		{
			cout << "\nError acount was not add because is used";
			break;
		}
		}
	}
};

