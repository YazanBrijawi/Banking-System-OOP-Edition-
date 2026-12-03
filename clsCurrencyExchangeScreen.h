#pragma once
#include <bits/stdc++.h>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrenciesList.h"
#include "clsFindCurrency.h"
#include "clsUpdateRate.h"
#include "clsCurrencyCalculator.h"
using namespace std;
void ShowCurrencyExchangeMenu();
class clsCurrencyExchangeScreen : protected clsScreen
{

private:
    enum EnCurrencyExchange
    {
        eListCurrencies = 1,
        eFindCurrencies = 2,
        eUpdateRate = 3,
        eCurrencyCalculator = 4,
        eMainMenu = 5
    };

    static short _ReadCurrencyExchangeOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadIntNumberBetween(1, 5, "Enter Number between 1 to 5? ");
        return Choice;
    }

    static void _ShowCurrenciesListScreen()
    {
        clsCurrenciesScreenList::ShowCurrencysList();
    }

    static void _ShowFindCurrenciesScreen()
    {
        clsFindCurrency::ShowFindCurrency();
    }

    static void _ShowUpdateRateScreen()
    {
        clsUpdateRate::ShowUpdateCurrencyRateScreen();
    }

    static void _ShowCurrencyCalculatorScreen()
    {
        clsCurrencyCalculator::ShowCurrencyCalculatorScreen();
    }

    static void _GoBackToCurrencyExchangeMenu()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Currency Exchange...\n";
        system("pause>0");
        ShowCurrencyExchangeMenu();
    }

    static void _PerfromCurrencyExchangeOption(EnCurrencyExchange MainMenuOption)
    {
        switch (MainMenuOption)
        {
        case EnCurrencyExchange::eListCurrencies:
        {
            system("cls");
            _ShowCurrenciesListScreen();
            _GoBackToCurrencyExchangeMenu();
            break;
        }
        case EnCurrencyExchange::eCurrencyCalculator:
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyExchangeMenu();
            break;

        case EnCurrencyExchange::eUpdateRate:
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrencyExchangeMenu();
            break;
        case EnCurrencyExchange::eFindCurrencies:
            system("cls");
            _ShowFindCurrenciesScreen();
            _GoBackToCurrencyExchangeMenu();
            break;

        case EnCurrencyExchange::eMainMenu:
            system("cls");
            break;
        }
    }

public:
    static void ShowCurrencyExchangeMenu()
    {

        system("cls");
        _DrawScreenHeader("\t\tCurrency Exchange Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Currencies List.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromCurrencyExchangeOption((EnCurrencyExchange)_ReadCurrencyExchangeOption());
    }
};