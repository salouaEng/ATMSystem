#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "UtensilsBiblio.h"  
#include <iostream>

using namespace std;
using namespace FunctionsLib;

sClient LoggedClient;
void GoBakcToTheMainMenu();
void MainMenuScreen();
void LoginScreen();
string ReadClientPinCode()
{
    string PinCode = "";
    cout << "\nPlease enter PinCode? ";
    cin >> PinCode;
    return PinCode;
}
enum eATMMenu { eQuickWithdraw = 1, eNormalWithdraw = 2, Diposit = 3, eCheckBalance = 4, eLogout = 5 };
enum eQuickWithDraw { eHandred=1,eTwoHd=2,eFourHd=3,eSixHd=4,eEghietHd=5};

void GoBakcToTheMainMenu() {
    cout << "\n please press key to go back to the main menu .........!";
    system("pause>0");
    MainMenuScreen();
}
void CheckBalance(sClient& client) {
    system("cls");
    cout << "\n\n===================================";
    cout << "\n      Check Balance screen           ";
    cout << "\n=====================================";
    cout << "\n your balance iss :" << client.AccountBalance;
   
}
void Logout() {
    system("cls");
    LoginScreen();
}
bool IsBalanceSufficient(int Amount) {
    return (LoggedClient.AccountBalance >= Amount);
}

bool DrawAmount(int Amount) {
    if (IsBalanceSufficient(Amount)) {
        vector <sClient>  clients = LoadCleintsDataFromFile(ClientsFileName);
            LoggedClient.AccountBalance-= Amount;
            for (sClient& C : clients)
            {
                if (C.AccountNumber == LoggedClient.AccountNumber)
                {
                    C.AccountBalance = LoggedClient.AccountBalance;
                    break;
                }
            }
            SaveCleintsDataToFile(ClientsFileName, clients);
             return true;
    }
    else {
        return false;
    }
}
bool DrawAmountManagement(int Amount) {
    char Answer = 'Y';
    cout << "Are you sure you want to discount your balance by : " << Amount << " Y/N ? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y') {
        if (DrawAmount(Amount)){
            cout << "\n Your Balance after Draw   is : " << LoggedClient.AccountBalance;
        return true;
    }
        else {
            cout << "Balance unsufficient !";
            return false;
        }
    }
    
    
}

void PerformeManageQuickDrawMenu(eQuickWithDraw choice) {
   
    switch (choice) {
    case eQuickWithDraw::eHandred: {
        DrawAmountManagement(100);
        GoBakcToTheMainMenu();
        break;
    }
    case eQuickWithDraw::eTwoHd: {
        DrawAmountManagement(200);

        break;
    }
    case eQuickWithDraw::eFourHd: {
        DrawAmountManagement(400);
        break;
    }
    case eQuickWithDraw::eSixHd: {
        DrawAmountManagement(600);
        break;
    }
    case eQuickWithDraw::eEghietHd: {
        DrawAmountManagement(800);
        break;
    }
    }
}
void QuickWithDrawScreen() {
    short choice = 0;
    system("cls");
    cout << "\n\n===================================";
    cout << "\n     Quick withdraw screen           ";
    cout << "\n=====================================";
    cout << "\n [1]  100 : \n";
    cout << " [2]  200 : \n";
    cout << " [3]  400 : \n";
    cout << " [4]  600 : \n";
    cout << " [5]  800 : \n";
    cout << "=======================================\n";
    cout << " Your Balance is : " << LoggedClient.AccountBalance<< "\n";
    cout << "please choose what to withdraw from 1 to 5 :\n";
    cin >> choice;
    PerformeManageQuickDrawMenu((eQuickWithDraw)choice);
}
void NormalWithDraw() {
    int amount = 0;
    system("cls");
    cout << "\n\n===================================";
    cout << "\n     Normal withdraw screen           ";
    cout << "\n=====================================";
    do {
        if (amount != 0) {
            cout << "\n\n this number is not a multiple of 5 please try again !\n";
        }
        cout << "\n please enter an amount multiple of 5 !";
        cin >> amount;
    } while (amount % 5 != 0);
    DrawAmountManagement(amount);

}
void DepositScreen() {
    system("cls");
    int amount = 0;
    cout << "please enter an amount to deposit !";
    cin >> amount;
    LoggedClient.AccountBalance += amount;
    vector <sClient>  clients = LoadCleintsDataFromFile(ClientsFileName);

    for (sClient& C : clients)
    {
        if (C.AccountNumber == LoggedClient.AccountNumber)
        {
            C.AccountBalance = LoggedClient.AccountBalance;
            break;
        }
    }
    SaveCleintsDataToFile(ClientsFileName, clients);
    cout << "\n your balance is increased succefully ! ";
    cout << "\n your balance is :" << LoggedClient.AccountBalance;
}
void PerfomeManageMainMenu(eATMMenu choice) {
    switch (choice) {
    case eATMMenu::eQuickWithdraw:
    {
        QuickWithDrawScreen();
        break;
    }
    case eATMMenu::eNormalWithdraw:
    {
        NormalWithDraw();
        GoBakcToTheMainMenu();
        break;
    }
    case eATMMenu::Diposit: 
    {
        DepositScreen();
        GoBakcToTheMainMenu();
        break;
    }
    case eATMMenu::eCheckBalance:
    { 
        CheckBalance(LoggedClient);
        GoBakcToTheMainMenu();
        break;
    }
    case eATMMenu::eLogout:
    {    
        Logout();
        break;
    }
    default:
    {
        cout << "\n Invalid choice!";
        GoBakcToTheMainMenu();
        break;
    }
    }
}
void MainMenuScreen() {
    int choice = 1;
    system("cls");
    cout << "\n\n===================================";
    cout << "\n      ATM main menu screen           ";
    cout << "\n=====================================";
    cout << "\n [1]  Quick Withdraw : \n";
    cout << " [2]  Normal Withdraw : \n";
    cout << " [3]  Diposit : \n";
    cout << " [4]  Check Balance : \n";
    cout << " [5]  Logout : \n";
    cout << "=====================================";
    cout << "\n choose what do you want to do [1,5] ? ";
    cin >> choice;
    PerfomeManageMainMenu(eATMMenu(choice));
    system("pause>0");
}
bool  Login(string AccountNumber, string CodePin) {
    vector <sClient> clients = LoadCleintsDataFromFile(ClientsFileName);
    if (FindClientByAccountNumber(AccountNumber, clients, LoggedClient)) {
        if (LoggedClient.PinCode == CodePin) return true;
        else return false;
    }
    else return false;
}
void LoginScreen() {
    bool logged = false;
    cout << "\n\n===================================";
    cout << "\n               Login                  ";
    cout << "\n=====================================";
    string AccountNumber, PinCode;
    do {
        if (!logged && AccountNumber != "" && PinCode != "") {
            system("cls");
            cout << "the AccountNmber or Pin Code isn't correct please try again !";
        }
        AccountNumber = ReadClientAccountNumber();
        PinCode = ReadClientPinCode();
        logged = Login(AccountNumber, PinCode);
    } while (!logged);
    MainMenuScreen();
}


int main()
{
    LoginScreen();
    return 0;
}