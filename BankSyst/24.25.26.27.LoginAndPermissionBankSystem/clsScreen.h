#pragma once
#include <iostream>
#include "Global.h"
using namespace std;
class clsScreen
{
protected:
	static void _DrawScreenHeader(string title, string subtitle = "")
	{
		cout << "\t\t\t\t-------------------------------------------\n";
		cout << "\t\t\t\t\t\t" << title;
		if (subtitle != "")
		{
			cout << "\n\t\t\t\t\t\t   " << subtitle;
		}
		cout << "\n\t\t\t\t------------------------------------------\n";
	}
    static bool CheckAccessDeniedMessage(clsUser::enPermissions Permission)
	{
		if (!CurentUser.IsUserFullAcess(Permission))
		{
			cout << "\n--------------------------------------";
			cout << "\nAccess denied,\nYou dont have permissions to do this,\nPlease contact your admin.";
			cout << "\n--------------------------------------";
			return false;
		}
		else
		{
			return true;
		}
		
	}
};

