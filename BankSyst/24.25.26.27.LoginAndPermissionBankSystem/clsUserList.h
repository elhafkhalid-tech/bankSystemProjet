#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include <iomanip>
class clsUserList : protected clsScreen
{
private:
	static void _PrintUserRecord(clsUser User)
	{
		cout << setw(8) << left << "" << "| " << setw(12) << left << User.username;
		cout << "| " << left << setw(25) << User.Fullname();
		cout << "| " << left << setw(12) << User.phone;
		cout << "| " << left << setw(20) << User.email;
		cout << "| " << left << setw(10) << User.password;
		cout << "| " << left << setw(12) << User.permission;
	}
public:
	static void ShowUserList()
	{
		vector <clsUser> vUser = clsUser::GetClientsList();
		string title = "User list Screen";
		string subtitle = to_string(vUser.size()) + " User (s) ";
		_DrawScreenHeader(title, subtitle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;
		cout << setw(8) << left << "" << "| " << left << setw(12) << "UserName";
		cout << "| " << left << setw(25) << "FullName";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(12) << "Permission";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;
		if (vUser.size() == 0)
			cout << "\n\t\t\t\t No Clients Available In the System!\n";
		else
		{
			for (clsUser User : vUser)
			{
				_PrintUserRecord(User);
				cout << endl;
			}
			cout << setw(8) << left << "" << "\n\t_______________________________________________________";
			cout << "______________________________________________\n" << endl;
		}
		
	}

};

