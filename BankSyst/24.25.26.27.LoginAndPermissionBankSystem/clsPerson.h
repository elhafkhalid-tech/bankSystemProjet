#pragma once
#include <iostream>
using namespace std;
class clsPerson
{
private:
    string _Firstname;
    string _Lastname;
    string _Email;
    string _Phone;
public:
    clsPerson(string firstname, string lastname, string email, string phone)
    {
        _Firstname = firstname;
        _Lastname = lastname;
        _Email = email;
        _Phone = phone;
    }
    void SetFirstname(string firstname)
    {
        _Firstname = firstname;
    }
    string Firstname()
    {
        return _Firstname;
    }
    __declspec(property(get = Firstname, put = SetFirstname))string firstname;
    void SetLastname(string lastname)
    {
        _Lastname = lastname;
    }
    string Lastname()
    {
        return _Lastname;
    }
    __declspec(property(get = Lastname, put = SetLastname))string lastname;
    string Fullname()
    {
        return _Firstname + " " + _Lastname;
    }
    void SetEmail(string email)
    {
        _Email = email;
    }
    string Email()
    {
        return _Email;
    }
    __declspec(property(get = Email, put = SetEmail))string email;
    void SetPhone(string phone)
    {
        _Phone = phone;
    }
    string Phone()
    {
        return _Phone;
    }
    __declspec(property(get = Phone, put = SetPhone))string phone;
};



