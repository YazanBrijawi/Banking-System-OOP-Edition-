#pragma once
#include <bits/stdc++.h>
#include "clsUtility.h"
#include "clsString.h"
using namespace std;
class clsCurrency
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1
    };
    enMode _Mode;
    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    double _Rate;

    static clsCurrency _ConvertLinetoCurrencyObject(string Line, string Separator = "#//#")
    {
        vector<string> vCurrencyData;
        vCurrencyData = clsString::Split(Line, Separator);
        return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2], stof(vCurrencyData[3]));
    }

    static vector<clsCurrency> _LoadCurrencysDataFromFile()
    {

        vector<clsCurrency> vCurrencys;

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {

            string Line;

            while (getline(MyFile, Line))
            {

                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);

                vCurrencys.push_back(Currency);
            }

            MyFile.close();
        }

        return vCurrencys;
    }

    static clsCurrency _GetEmptyCurrencyObject()
    {
        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
    }

    static string _ConverCurrencyObjectToLine(clsCurrency Currency, string Separator = "#//#")
    {

        string CurrencyRecord = "";
        CurrencyRecord += Currency.Country() + Separator;
        CurrencyRecord += Currency.CurrencyCode() + Separator;
        CurrencyRecord += Currency.CurrencyName() + Separator;
        CurrencyRecord += to_string(Currency.Rate()) + Separator;

        return CurrencyRecord;
    }

    static void _SaveCurrencysDataToFile(vector<clsCurrency> vCurrencys)
    {

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::out); // overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsCurrency U : vCurrencys)
            {

                DataLine = _ConverCurrencyObjectToLine(U);
                MyFile << DataLine << endl;
            }

            MyFile.close();
        }
    }

    static void _SaveCurrencyDataToFile(vector<clsCurrency> vCurrencys)
    {

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::out); // overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsCurrency U : vCurrencys)
            {

                DataLine = _ConverCurrencyObjectToLine(U);
                MyFile << DataLine << endl;
            }

            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsCurrency> _vCurrencys;
        _vCurrencys = _LoadCurrencysDataFromFile();

        for (clsCurrency &U : _vCurrencys)
        {
            if (U._CurrencyCode == _CurrencyCode)
            {
                U = *this;
                break;
            }
        }

        _SaveCurrencyDataToFile(_vCurrencys);
    }

public:
    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, double Rate)
    {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;
    }

    string Country()
    {
        return _Country;
    }
    string CurrencyCode()
    {
        return _CurrencyCode;
    }
    string CurrencyName()
    {
        return _CurrencyName;
    }

    double Rate()
    {
        return _Rate;
    }
    void UpdateRate(double NewRate)
    {
        _Rate = NewRate;
        _Update();
    }

    static clsCurrency FindByCode(string CurrencyCode)
    {
        CurrencyCode = clsString::UpperAllString(CurrencyCode);
        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
                if (clsString::UpperAllString(Currency.CurrencyCode()) == CurrencyCode)
                {
                    MyFile.close();
                    return Currency;
                }
            }

            MyFile.close();
        }

        return _GetEmptyCurrencyObject();
    }

    static clsCurrency FindByCountry(string Country)
    {
        Country = clsString::UpperAllString(Country);
        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
                if (clsString::UpperAllString(Currency.Country()) == Country)
                {
                    MyFile.close();
                    return Currency;
                }
            }

            MyFile.close();
        }

        return _GetEmptyCurrencyObject();
    }
    static bool IsCurrencyExist(string CurrencyCode)
    {
        clsCurrency C1 = clsCurrency::FindByCode(CurrencyCode);
        return (!C1.IsEmpty());
    }
    static vector<clsCurrency> GetCurrencysList()
    {
        return _LoadCurrencysDataFromFile();
    }
    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    double ConvertToUSD(double Amount)
    {
        return (double)(Amount / Rate());
    }
    double ConvertToOtherCurrency(double Amount, clsCurrency Currency2)
    {
        double AmountInUSD = ConvertToUSD(Amount);
        if (Currency2.CurrencyCode() == "USD")
        {
            return AmountInUSD;
        }

        return (double)(AmountInUSD * Currency2.Rate());
    }
};