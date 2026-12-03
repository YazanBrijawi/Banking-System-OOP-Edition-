#pragma once
#include <bits/stdc++.h>
#include "clsCurrenciesList.h"
#include "clsCurrency.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;
class clsFindCurrency : protected clsScreen
{

    enum eChoice
    {
        eFindByCode = 1,
        eFindByName = 2
    };

    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\nCurrency Card:\n";
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.Country();
        cout << "\nCode       : " << Currency.CurrencyCode();
        cout << "\nName       : " << Currency.CurrencyName();
        cout << "\nRate(1$) = : " << Currency.Rate();

        cout << "\n_____________________________\n";
    }

    static short _ReadFindOption()
    {
        cout << setw(37) << left << "" << "\nFind By: [1]Code Or [2]Country ?\n";
        short Choice = clsInputValidate::ReadIntNumberBetween(1, 2, "Enter Number between 1 to 2? ");
        return Choice;
    }

    static void _FindByCode()
    {
        cout << "Please Enter CurrencyCode\n";
        clsCurrency Currency = clsCurrency::FindByCode(clsInputValidate::ReadString());
        _PrintCurrency(Currency);
    }

    static void _FindByName()
    {
        cout << "Please Enter Currency Name\n";
        clsCurrency Currency = clsCurrency::FindByCountry(clsInputValidate::ReadString());
        _PrintCurrency(Currency);
    }

    static void _PerfromFindOption(eChoice Option)
    {
        switch (Option)
        {
        case eChoice::eFindByCode:
            _FindByCode();
            break;

        case eChoice::eFindByName:
            _FindByName();
            break;
        }
    }

public:
    static void ShowFindCurrency()
    {
        system("cls");
        _DrawScreenHeader("\t\tFind Currency  Screen");
        _PerfromFindOption((eChoice)_ReadFindOption());
    }
};